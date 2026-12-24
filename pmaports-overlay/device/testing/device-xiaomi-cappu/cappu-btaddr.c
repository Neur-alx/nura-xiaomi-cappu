/*
 * cappu-btaddr: program the factory Bluetooth address on BCM4356 (Xiaomi Mi Pad 3).
 *
 * The controller boots out of patch RAM with a shared default BD_ADDR from the .hcd
 * firmware file. This helper binds hci0 via HCI_CHANNEL_USER before bluetoothd starts
 * and sends Broadcom Write_BD_ADDR (OGF 0x3F, OCF 0x0001, opcode 0xFC01) with the
 * 6-byte address in LSB-first wire order.
 *
 * Usage: cappu-btaddr [MAC_FILE] [HCI_INDEX]
 *   MAC_FILE: text file containing XX:XX:XX:XX:XX:XX (default: /run/cappu-bt-mac)
 *
 * SPDX-License-Identifier: MIT
 */

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <linux/rfkill.h>
#include <poll.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#ifndef AF_BLUETOOTH
#define AF_BLUETOOTH 31
#endif
#define BTPROTO_HCI 1
#define HCI_CHANNEL_USER 1

struct sockaddr_hci {
	sa_family_t hci_family;
	unsigned short hci_dev;
	unsigned short hci_channel;
};

#define H4_COMMAND 0x01
#define H4_EVENT 0x04
#define EVT_CMD_COMPLETE 0x0e
#define EVT_CMD_STATUS 0x0f
#define OP_RESET 0x0c03
#define OP_READ_BD_ADDR 0x1009
#define OP_BCM_WRITE_BD_ADDR 0xfc01

#define OPEN_WAIT_MS 15000
#define CMD_TIMEOUT_MS 2000

static int64_t now_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static int read_mac_text(const char *path, uint8_t addr[6])
{
	FILE *fp = fopen(path, "r");
	char buf[64];
	unsigned int b[6];
	int i;

	if (!fp) {
		fprintf(stderr, "cappu-btaddr: cannot open %s: %s\n", path, strerror(errno));
		return -1;
	}
	if (!fgets(buf, sizeof(buf), fp)) {
		fclose(fp);
		fprintf(stderr, "cappu-btaddr: empty file %s\n", path);
		return -1;
	}
	fclose(fp);

	if (sscanf(buf, "%2x:%2x:%2x:%2x:%2x:%2x",
		   &b[0], &b[1], &b[2], &b[3], &b[4], &b[5]) != 6) {
		fprintf(stderr, "cappu-btaddr: invalid MAC format in %s\n", path);
		return -1;
	}
	for (i = 0; i < 6; i++)
		addr[i] = (uint8_t)b[i];

	static const uint8_t zero[6] = {0};
	static const uint8_t ones[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
	if (!memcmp(addr, zero, 6) || !memcmp(addr, ones, 6) || (addr[0] & 0x01)) {
		fprintf(stderr, "cappu-btaddr: invalid unicast MAC in %s\n", path);
		return -1;
	}
	return 0;
}

static void sleep_ms(long ms)
{
	struct timespec nap = {
		.tv_sec = ms / 1000,
		.tv_nsec = (ms % 1000) * 1000000L,
	};
	nanosleep(&nap, NULL);
}

struct hci_rfkill {
	int found;
	uint32_t idx;
	int reblock;
};

static int find_hci_rfkill(unsigned short dev, struct hci_rfkill *rk,
			   char *soft_path, size_t soft_sz)
{
	char dir_path[PATH_MAX];
	char idx_path[PATH_MAX];
	DIR *dir;
	struct dirent *ent;

	snprintf(dir_path, sizeof(dir_path), "/sys/class/bluetooth/hci%u", dev);
	dir = opendir(dir_path);
	if (!dir)
		return -1;

	while ((ent = readdir(dir)) != NULL) {
		if (strncmp(ent->d_name, "rfkill", 6) == 0) {
			int n = snprintf(soft_path, soft_sz, "%s/%s/soft",
					 dir_path, ent->d_name);
			int m = snprintf(idx_path, sizeof(idx_path), "%s/%s/index",
					 dir_path, ent->d_name);
			closedir(dir);
			if (n <= 0 || (size_t)n >= soft_sz ||
			    m <= 0 || (size_t)m >= sizeof(idx_path))
				return -1;
			FILE *fp = fopen(idx_path, "r");
			unsigned int idx = 0;
			if (!fp || fscanf(fp, "%u", &idx) != 1) {
				if (fp)
					fclose(fp);
				return -1;
			}
			fclose(fp);
			rk->found = 1;
			rk->idx = (uint32_t)idx;
			return 0;
		}
	}
	closedir(dir);
	return -1;
}

static int read_rfkill_soft(const char *path)
{
	int fd = open(path, O_RDONLY | O_CLOEXEC);
	char c = 0;

	if (fd < 0)
		return -1;
	ssize_t n = read(fd, &c, 1);
	close(fd);
	if (n != 1 || (c != '0' && c != '1'))
		return -1;
	return c;
}

static int set_rfkill_soft(uint32_t idx, uint8_t soft)
{
	int fd = open("/dev/rfkill", O_WRONLY | O_CLOEXEC);
	struct rfkill_event ev;

	if (fd < 0) {
		fprintf(stderr, "cappu-btaddr: cannot open /dev/rfkill: %s\n",
			strerror(errno));
		return -1;
	}
	memset(&ev, 0, sizeof(ev));
	ev.idx = idx;
	ev.type = RFKILL_TYPE_BLUETOOTH;
	ev.op = RFKILL_OP_CHANGE;
	ev.soft = soft;
	ssize_t n = write(fd, &ev, sizeof(ev));
	int e = errno;
	close(fd);
	if (n != (ssize_t)sizeof(ev)) {
		fprintf(stderr, "cappu-btaddr: /dev/rfkill write failed: %s\n",
			strerror(e));
		return -1;
	}
	return 0;
}

static int try_unblock_rfkill(unsigned short dev, struct hci_rfkill *rk)
{
	char soft_path[PATH_MAX];

	if (rk->reblock)
		return 0;
	if (find_hci_rfkill(dev, rk, soft_path, sizeof(soft_path)) != 0)
		return 0;
	if (read_rfkill_soft(soft_path) != '1')
		return 0;
	fprintf(stderr, "cappu-btaddr: temporarily unblocking rfkill%u for hci%u\n",
		rk->idx, dev);
	if (set_rfkill_soft(rk->idx, 0) != 0)
		return -1;
	rk->reblock = 1;
	sleep_ms(150);
	return 1;
}

static int open_user_channel(unsigned short dev, struct hci_rfkill *rk)
{
	int64_t deadline = now_ms() + OPEN_WAIT_MS;
	int last_err = 0;

	if (try_unblock_rfkill(dev, rk) < 0)
		return -1;

	for (;;) {
		int fd = socket(AF_BLUETOOTH, SOCK_RAW | SOCK_CLOEXEC, BTPROTO_HCI);
		if (fd < 0) {
			fprintf(stderr, "cappu-btaddr: HCI socket failed: %s\n", strerror(errno));
			return -1;
		}
		struct sockaddr_hci sa = {
			.hci_family = AF_BLUETOOTH,
			.hci_dev = dev,
			.hci_channel = HCI_CHANNEL_USER,
		};
		if (bind(fd, (struct sockaddr *)&sa, sizeof(sa)) == 0)
			return fd;

		int e = errno;
		close(fd);
		if (e == ERFKILL && !rk->reblock) {
			int r = try_unblock_rfkill(dev, rk);
			if (r > 0)
				continue;
			if (r < 0)
				return -1;
		}
		if ((e != ENODEV && e != EBUSY) || now_ms() >= deadline) {
			fprintf(stderr, "cappu-btaddr: hci%u user channel bind failed: %s (errno %d)\n",
				dev, strerror(e), e);
			return -1;
		}
		if (e != last_err) {
			fprintf(stderr, "cappu-btaddr: waiting for hci%u (%s)\n",
				dev, strerror(e));
			last_err = e;
		}
		sleep_ms(250);
	}
}

static int hci_cmd(int fd, uint16_t opcode, const uint8_t *par, uint8_t par_len,
		   uint8_t *ret, size_t ret_len)
{
	uint8_t pkt[4 + 255];

	pkt[0] = H4_COMMAND;
	pkt[1] = (uint8_t)(opcode & 0xff);
	pkt[2] = (uint8_t)(opcode >> 8);
	pkt[3] = par_len;
	if (par_len)
		memcpy(pkt + 4, par, par_len);

	if (write(fd, pkt, (size_t)(4 + par_len)) != 4 + par_len) {
		fprintf(stderr, "cappu-btaddr: write 0x%04x failed: %s\n",
			opcode, strerror(errno));
		return -1;
	}

	int64_t deadline = now_ms() + CMD_TIMEOUT_MS;
	for (;;) {
		int64_t left = deadline - now_ms();
		if (left <= 0) {
			fprintf(stderr, "cappu-btaddr: command 0x%04x timed out\n", opcode);
			return -1;
		}
		struct pollfd p = { .fd = fd, .events = POLLIN };
		int r = poll(&p, 1, (int)left);
		if (r < 0 && errno == EINTR)
			continue;
		if (r < 0) {
			fprintf(stderr, "cappu-btaddr: poll 0x%04x failed: %s\n",
				opcode, strerror(errno));
			return -1;
		}
		if (r == 0)
			continue;

		uint8_t ev[1 + 2 + 255];
		ssize_t n = read(fd, ev, sizeof(ev));
		if (n < 0) {
			if (errno == EINTR || errno == EAGAIN)
				continue;
			fprintf(stderr, "cappu-btaddr: read 0x%04x failed: %s\n",
				opcode, strerror(errno));
			return -1;
		}
		if (n < 3 || ev[0] != H4_EVENT)
			continue;
		if (ev[1] == EVT_CMD_COMPLETE && n >= 7 &&
		    (ev[4] | ((uint16_t)ev[5] << 8)) == opcode) {
			if (ret && ret_len) {
				if ((size_t)n - 7 < ret_len) {
					fprintf(stderr, "cappu-btaddr: short response for 0x%04x\n",
						opcode);
					return -1;
				}
				memcpy(ret, ev + 7, ret_len);
			}
			return ev[6];
		}
		if (ev[1] == EVT_CMD_STATUS && n >= 7 &&
		    (ev[5] | ((uint16_t)ev[6] << 8)) == opcode && ev[3]) {
			return ev[3];
		}
	}
}

static int address_matches(int fd, const uint8_t wire[6])
{
	uint8_t got[6];
	int st = hci_cmd(fd, OP_READ_BD_ADDR, NULL, 0, got, sizeof(got));

	if (st != 0) {
		if (st > 0)
			fprintf(stderr, "cappu-btaddr: Read_BD_ADDR status 0x%02x\n", st);
		return -1;
	}
	return memcmp(got, wire, 6) == 0 ? 1 : 0;
}

int main(int argc, char **argv)
{
	const char *path = argc >= 2 ? argv[1] : "/run/cappu-bt-mac";
	unsigned short dev = argc >= 3 ? (unsigned short)atoi(argv[2]) : 0;
	uint8_t addr[6], wire[6];
	struct hci_rfkill rk = {0};
	int i, fd = -1, st, m, rc = 1;

	if (argc > 3) {
		fprintf(stderr, "usage: cappu-btaddr [MAC_FILE] [HCI_INDEX]\n");
		return 2;
	}

	if (read_mac_text(path, addr) != 0)
		return 0;

	/* Broadcom Write_BD_ADDR and Read_BD_ADDR use LSB-first wire order. */
	for (i = 0; i < 6; i++)
		wire[i] = addr[5 - i];

	fd = open_user_channel(dev, &rk);
	if (fd < 0)
		goto out;

	m = address_matches(fd, wire);
	if (m == 1) {
		rc = 0;
		goto out;
	}
	if (m < 0)
		goto out;

	st = hci_cmd(fd, OP_BCM_WRITE_BD_ADDR, wire, sizeof(wire), NULL, 0);
	if (st != 0) {
		if (st > 0)
			fprintf(stderr, "cappu-btaddr: Write_BD_ADDR status 0x%02x\n", st);
		goto out;
	}

	m = address_matches(fd, wire);
	if (m == 0) {
		st = hci_cmd(fd, OP_RESET, NULL, 0, NULL, 0);
		if (st != 0) {
			if (st > 0)
				fprintf(stderr, "cappu-btaddr: Reset status 0x%02x\n", st);
			goto out;
		}
		m = address_matches(fd, wire);
	}
	if (m == 1)
		rc = 0;
	else if (m == 0)
		fprintf(stderr, "cappu-btaddr: controller did not apply BD_ADDR\n");

out:
	if (fd >= 0)
		close(fd);
	if (rk.reblock) {
		if (set_rfkill_soft(rk.idx, 1) == 0)
			fprintf(stderr, "cappu-btaddr: restored rfkill%u soft-block for hci%u\n",
				rk.idx, dev);
		else
			rc = 1;
	}
	return rc;
}
