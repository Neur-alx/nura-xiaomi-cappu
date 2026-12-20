#!/bin/sh
# SPDX-License-Identifier: GPL-2.0-only
case "$1" in
	deconfig)
		ip -4 addr flush dev "$interface" 2>/dev/null || true
		;;
	bound|renew)
		ip -4 addr flush dev "$interface" 2>/dev/null || true
		ip -4 addr add "${ip}/${mask:-24}" ${broadcast:+broadcast "$broadcast"} dev "$interface"
		ip -4 link set dev "$interface" up
		if [ -n "$router" ]; then
			while ip -4 route del default dev "$interface" 2>/dev/null; do :; done
			for gw in $router; do
				ip -4 route add default via "$gw" dev "$interface" && break
			done
		fi
		if [ -n "$dns" ]; then
			: > /etc/resolv.conf
			for d in $dns; do
				echo "nameserver $d" >> /etc/resolv.conf
			done
		fi
		;;
esac
exit 0
