# Nura Linux on Xiaomi Mi Pad 3 (`cappu`)

Unofficial mainline Linux (`v7.4-rc7`) kernel patchset, Device Tree, Mesa patches, and Nura / postmarketOS packaging overlay for the **Xiaomi Mi Pad 3 (`cappu`, MediaTek MT8176)**.

> **Warning:** Stock Little Kernel (LK) has no `fastboot boot` and expects a standard Android v0 boot image without an MTK header (`mmcblk0p7`). Back up device partitions and keep recovery ready before flashing — see [TWRP `twrp-3.7.0_11-0-cappu-r4`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r4) (dual-mode Android/Linux storage, `e2fsprogs 1.47.4` `fuse2fs` + `e2fsck-147`, clean FUSE unmount on shutdown/reboot, RTC clock fix, MTP/Backup/Restore, passwordless rescue SSH at `ssh root@172.16.42.1`, and 1-click return to Android via `Wipe -> Format Data`).

## Quick Install (Prebuilt TWRP-Flashable Release)

Grab **[Nura Linux `v1.0-beta1`](https://github.com/Neur-alx/nura-xiaomi-cappu/releases/tag/v1.0-beta1)** (`nura-xiaomi-cappu-v1.0-beta1-twrp.zip`) and flash it with the recommended dual-mode recovery **[TWRP `twrp-3.7.0_11-0-cappu-r4`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r4)** (required for `zstd` + `sgdisk` support):

1. Flash `twrp-3.7.0_11-0-cappu-r4` and boot into TWRP.
2. Flash `nura-xiaomi-cappu-v1.0-beta1-twrp.zip` via Internal Storage (automatically staged to RAM `/tmp` before unmounting), USB-OTG, or `adb sideload nura-xiaomi-cappu-v1.0-beta1-twrp.zip`.
3. Reboot System. Default login is **`user`** / PIN **`123456`** — change it right away with `passwd`.

- **Auto-resize:** On first boot, the root partition automatically expands to fill the entire `userdata` partition (~54 GiB).
- **Rescue SSH:** In TWRP `r4`, connect via USB and run `ssh root@172.16.42.1`.
- **Return to Android:** Boot TWRP `r4` and run `Wipe -> Format Data -> yes` (automatically zaps the Linux GPT), then restore an Android backup or flash a ROM.

## Hardware Baseline & Status

- **SoC:** MediaTek MT8176 (4× Cortex-A53 + 2× Cortex-A72)
- **RAM:** 4 GiB (`3874 MiB` usable, `128 MiB` CMA)
- **Kernel:** Mainline `v7.4-rc7` (uncompressed `Image` must stay under the `28 MiB` LK decompression limit)
- **Boot image:** Android v0, no MTK header (`pagesize=2048`, `base=0x40000000`, `kernel_offset=0x00080000`, `ramdisk_offset=0x09000000`, `tags_offset=0x0e000000`, `CONFIG_CMDLINE_FORCE=y` because LK truncates cmdline around ~99 bytes)

| Subsystem | Status | Details |
| :--- | :--- | :--- |
| **CPU / SMP / Thermal** | Working | 6 cores (`0-5`, A53 `0.51–1.70 GHz`, A72 `0.51–2.11 GHz`), PSCI v0.1 + `mtk-cpu-mtcmos` ([0006](patches/0006-arm64-psci-let-a-platform-power-a-CPU-s-domain-after.patch)–[0008](patches/0008-soc-mediatek-mtk-cpu-mtcmos-add-the-MT8176-in-the-Xi.patch)), `mtk-cpufreq` (`schedutil`), `cpu-thermal` (`1100b000.thermal`), FHCTL DDS mask fix ([0026](patches/0026-clk-mediatek-mt8173-fix-fhctl-dds-mask-width.patch)) |
| **Display & IOMMU** | Working | Dual-DSI Sharp `NT35523` (`1536×2048`, `card1-DSI-1`), `mediatek-drm` (`UFO_LR` + `DISP_SPLIT1`, dual-link `mtk_dsi`, `panel-novatek-nt35523`; [0009](patches/0009-pmdomain-mediatek-take-over-domains-the-bootloader-l.patch)–[0018](patches/0018-drm-panel-add-the-Sharp-NT35523-dual-DSI-panel-of-th.patch)), M4U IOMMU (`enable_4GB=1`, [0019](patches/0019-iommu-ovl0-handover-and-m4u-fix.patch)) |
| **GPU (PowerVR GX6250)** | Working | `13000000.gpu` (`card0` + `renderD128`, `powervr`, `rogue_4.40.2.51_v1.fw`, `650 MHz`, `DA9212` `VBUCKA`/`VBUCKB`), native `WLR_RENDERER=vulkan` with `mesa-patches/` (GTK apps use `GSK_RENDERER=cairo`), `wlroots-patches/` `vulkan_read_pixels()` `HOST_VISIBLE` fallback ([`wlroots!5609`](https://gitlab.freedesktop.org/wlroots/wlroots/-/merge_requests/5609)), `VK_KHR_display` scanout, system-sleep PM ([0020](patches/0020-clk-mediatek-mt8173-mfgtop-no-clk-api-power-on.patch)–[0022](patches/0022-drm-imagination-dont-hold-queues-lock-on-reset.patch), [0031](patches/0031-drm-imagination-system-sleep-pm.patch), [0044](patches/0044-drm-imagination-reset-and-close-hardening.patch)) |
| **VPU & Video Codec** | Working | `mtk-vpu` (MD32 SRAM power-on via SPM, [0030](patches/0030-media-mediatek-vpu-power-on-md32-sram.patch)), `mtk-vcodec` / `mdp` fixes ([0040](patches/0040-media-mediatek-vcodec-unique-venc-debugfs.patch), [0045](patches/0045-media-mediatek-vcodec-mdp-mt8173-fixes.patch)) |
| **Deep Sleep (`mem`)** | Working | `s2idle [deep]` via MT8176 SPM suspend (`spm_suspend_pcm[]`, 4-GiB DRAM remap `+0x40000000`, `SPM_MD32_SRAM_CON` save/restore; [0032](patches/0032-soc-mediatek-mt8176-spm-suspend.patch)). Measured drain `~0.13 %/h`. Wake: power key, RTC alarm, Hall lid (`SW_LID`), keypad |
| **Audio** | Partial | Playback working (`mtk-rt5659`, `mt8173-afe-pcm`, `RT5659` `i2c6 0x1b`, dual `TFA9891` `i2c6 0x34`/`0x37`, `Headset Jack`; [0023](patches/0023-asoc-tfa989x-add-tfa9891-support.patch)–[0024](patches/0024-asoc-mediatek-mt8173-add-rt5659-tfa9891-machine.patch)) + UCM2 (`HiFi.conf` incl. `Mic` source on `IN3`/`BST3`). Internal mic capture requires removing `realtek,dmic1-data-pin = <2>` (`I2S2_PIN_GPIO`) and routing `"Int Mic"` to `IN3P`/`IN3N` (`MICBIAS2`) in the next kernel build |
| **Cameras & ISP 3.0** | Working | Front `S5K5E8` (5 MP `2592×1944` `BA10`, 2-lane), rear `S5K3L8` (13 MP sensor; `1288×728` 30 fps preview & 2K/728p pipeline, 4-lane), `DW9763` VCM (`i2c3 0x0e`; [0037](patches/0037-media-i2c-dw9714-dw9763-support.patch)–[0039](patches/0039-media-i2c-s5k2xx-s5k3l8-1288x728.patch)), ISP 3.0 `mtk-seninf` (integrated 24 MHz MCLK) / `mtk-camsv` ([0035](patches/0035-media-mediatek-isp30-mt8176.patch)), V4L2 subdev streams API ([0036](patches/0036-media-v4l2-subdev-enable-streams-api.patch)), `libcamera` SoftISP (`s5k3l8.yaml`), camera-only PipeWire/WirePlumber |
| **Storage** | Working | eMMC HS400 (`mmc0`, 58.2 GiB) |
| **Connectivity & USB-C** | Working | `BCM4356/2` SDIO Wi-Fi (`mmc3`, `wlan0`), Bluetooth `hci0` (`uart1`, `BCM4356A2.hcd`), USB-C `TUSB320` (`i2c6 0x47`, `extcon0`, `DISABLE_RD_RP` clear; [0029](patches/0029-extcon-usbc-tusb320-clear-disable-rd-rp.patch)), USB-Ethernet gadget (`mtu3`, ECM `172.16.42.1/24`; [0005](patches/0005-usb-mtu3-callbacks-irqs-off.patch), [0046](patches/0046-usb-mtu3-fix-suspend-after-soft-disconnect.patch)) |
| **Power / RTC / Reboot** | Working | MT6397 poweroff ([0025](patches/0025-power-reset-mt6397-poweroff.patch)), MT6397 RTC 32 kHz clock ([0028](patches/0028-rtc-mt6397-provide-32khz-clock.patch)), `mtk_wdt` reboot (`priority=130`; [0001](patches/0001-mtk-wdt-stop-bootloader-wdt.patch), [0003](patches/0003-mtk-wdt-restart-priority.patch)), `BQ24297` charger + guard timer + `BQ27520` fuel gauge |
| **Input / Sensors / LED** | Working | `FT5x46` touch + capacitive keys ([0043](patches/0043-input-edt-ft5x06-add-virtual-keys.patch)) & `white:kbd_backlight` (`GPIO11`), `LP8556` backlight, `TPS65132` panel bias, `BMI160` IMU, `CM3232` ALS, `AK09916` mag, `KTD2026` RGB LED, Hall switch (`SW_LID`), power/volume keys |

### Known Issues

- **Internal microphone capture (kernel `#45`):** Physical internal mic is analog `IN3`/`BST3` biased by `MICBIAS2` (not `DMIC1` on `GPIO5`). `HiFi.conf` exposes `alsa_input.platform-sound.HiFi__Mic__source` with the `IN3`/`BST3` route, but kernel `#45` sets `RT5659_GPIO_CTRL_3` (`0x00c2`) = `RT5659_I2S2_PIN_GPIO` due to `realtek,dmic1-data-pin = <2>` in DTS and does not yet auto-power `MICBIAS2` for `"Int Mic"`. Fix pending in the next kernel rebuild.
- **Rear full-res `4208×3120` capture:** Exceeds the 400 MHz 1-pixel `CAMSV` clock (`449.6 MP/s`); 2-pixel mode is not yet working.

## Repository Layout

- `patches/` — Kernel patch series (`0001`–`0047`) on top of mainline `v7.4-rc7` (`0027` and `0034` unused; `0035` integrates the 24 MHz MCLK CCF provider into `mtk-seninf`).
- `dts/` — `mt8176-xiaomi-cappu.dts` Device Tree source.
- `kernel-config/` — `m1-cappu.fragment` kernel configuration fragment on top of `arm64` `defconfig`.
- `mesa-patches/` — 6 Mesa 26.3.2 PowerVR (`pvr`) compositor patches (upstream MRs !46452 & !47573, dmabuf linear filter, deferred fenced VMA unmap, `VK_PIPELINE_STAGE_2_NONE` signal `stageMask` fix, fenced CSB BO recycle pool).
- `wlroots-patches/` — `wlroots` `vulkan_read_pixels()` `HOST_VISIBLE` fallback patch for screenshots / overview thumbnails on PowerVR (`wlroots!5609`).
- `initramfs/` — Minimal standalone bringup initramfs (`init`, `udhcpc-wifi.sh`).
- `pmaports-overlay/` — Packaging overlay for `device-xiaomi-cappu`, `firmware-xiaomi-cappu`, `linux-xiaomi-cappu` (including `config-xiaomi-cappu.aarch64`), and `mesa-vulkan-imagination-cappu`.
- `.github/workflows/` — Manual `workflow_dispatch` kernel + boot image build check (`build-kernel-bootimg.yml`).

## Build & Firmware Overview

### Kernel & Boot Image

The complete patch series (`0001`–`0047`) plus the Device Tree commit are also published as a ready-to-build branch in [Neur-alx/linux (`xiaomi-cappu-v7.4-rc7`)](https://github.com/Neur-alx/linux/tree/xiaomi-cappu-v7.4-rc7), referenced directly by `pmaports-overlay/device/testing/linux-xiaomi-cappu/APKBUILD`.

1. Clone [`Neur-alx/linux` (`xiaomi-cappu-v7.4-rc7`)](https://github.com/Neur-alx/linux/tree/xiaomi-cappu-v7.4-rc7), **or** check out mainline Linux `v7.4-rc7`, apply `patches/*.patch` in numeric order, and copy `dts/mt8176-xiaomi-cappu.dts` to `arch/arm64/boot/dts/mediatek/`.
2. Merge `kernel-config/m1-cappu.fragment` onto `arm64` `defconfig` (or use `pmaports-overlay/device/testing/linux-xiaomi-cappu/config-xiaomi-cappu.aarch64`).
3. Cross-compile `Image.gz`, `mediatek/mt8176-xiaomi-cappu.dtb`, and modules for `arm64`, keeping `Image` below `28 MiB`.
4. Pack `Image.gz-dtb` with your initramfs using the Android v0 offsets above (see `.github/workflows/build-kernel-bootimg.yml` for the exact header packer) and flash to `/dev/mmcblk0p7`.

### Mesa

`pmaports-overlay/device/testing/mesa-vulkan-imagination-cappu/` builds a standalone PowerVR-only Vulkan ICD (`provides="mesa-vulkan-imagination=$pkgver-r99"`, `provider_priority=100`) from Mesa `26.3.2` with all 6 patches from `mesa-patches/` bundled directly in the package directory. `device-xiaomi-cappu` depends on it so fresh `pmbootstrap` builds start with native `WLR_RENDERER=vulkan`. The deferred DRM VMA unmap fix is also pushed for upstream review on [`Neur-alx/mesa` (`pvr-defer-vma-unmap`)](https://gitlab.freedesktop.org/Neur-alx/mesa/-/tree/pvr-defer-vma-unmap).

### Plug-and-Play Firmware

- **`firmware-xiaomi-cappu`** (`pmaports-overlay/device/testing/firmware-xiaomi-cappu/`, `license="proprietary"`):
  - Bundles the device-specific calibration and Bluetooth patch files not shipped in upstream Alpine/Nura packages: `brcmfmac4356-sdio.txt` (plus `brcmfmac4356-sdio.xiaomi,cappu.txt` symlink) and `BCM4356A2.hcd` (plus `BCM4354A2.hcd` / `BCM4354.hcd` symlinks).
  - Pulls `linux-firmware-brcm` via `depends=` for the identical `brcmfmac4356-sdio.bin.zst` and `brcmfmac4356-sdio.clm_blob.zst` blobs (with `xiaomi,cappu` symlinks created in `package()`).
- **Distribution packages (`device-xiaomi-cappu` `depends=`):**
  - `firmware-powervr-gx6250` (Nura / postmarketOS `community` — provides `rogue_4.40.2.51_v1.fw`).
  - `linux-firmware-mediatek` (Alpine `edge/main` — provides MT8173/MT8176 VPU firmware).

## Credits

This port builds directly on the work of:

- **Ryan Brue** ([ryanabx/linux — `ryanabx/devices/amazon-suez`](https://github.com/ryanabx/linux/tree/ryanabx/devices/amazon-suez)) — MT8173/MT8176 power, SPM suspend-to-RAM, PowerVR, FHCTL, USB, RTC, and vcodec/mdp patches ([0004](patches/0004-pinctrl-mediatek-common-v1-raw-spinlock.patch)–[0007](patches/0007-soc-mediatek-add-the-MT8173-CPU-MTCMOS-power-sequenc.patch), [0020](patches/0020-clk-mediatek-mt8173-mfgtop-no-clk-api-power-on.patch)–[0022](patches/0022-drm-imagination-dont-hold-queues-lock-on-reset.patch), [0026](patches/0026-clk-mediatek-mt8173-fix-fhctl-dds-mask-width.patch), [0028](patches/0028-rtc-mt6397-provide-32khz-clock.patch), [0031](patches/0031-drm-imagination-system-sleep-pm.patch)–[0032](patches/0032-soc-mediatek-mt8176-spm-suspend.patch), [0044](patches/0044-drm-imagination-reset-and-close-hardening.patch)–[0047](patches/0047-clocksource-timer-mediatek-sched-clock-and-irq.patch)).
- **Todd Chamberlain (`t-chamb`)** ([t-chamb/linux](https://github.com/t-chamb/linux), [t-chamb/mipad3-mainline](https://github.com/t-chamb/mipad3-mainline)) — Mi Pad 3 (`cappu`) / MT8176 base bringup, dual-link DSI / `DISP_SPLIT` + `UFO_LR`, Sharp `NT35523` panel driver, and initial device tree ([0008](patches/0008-soc-mediatek-mtk-cpu-mtcmos-add-the-MT8176-in-the-Xi.patch)–[0018](patches/0018-drm-panel-add-the-Sharp-NT35523-dual-DSI-panel-of-th.patch), base `dts/mt8176-xiaomi-cappu.dts`).
- **Youngjoon Lee** — MT8173 `vcodec`/`mdp` fixes included in [0045](patches/0045-media-mediatek-vcodec-mdp-mt8173-fixes.patch).
- **Chen-Yu Tsai** — `timer-mediatek` `sched_clock` guard upstream patch in [0047](patches/0047-clocksource-timer-mediatek-sched-clock-and-irq.patch).
- **Tuan Kiet Huynh** & **Andrii Cherniavskyi** — Samsung `S5K5E8` camera sensor driver ([0033](patches/0033-media-i2c-add-s5k5e8-and-s5k3l8.patch)).
- **`msm8953-mainline` contributors** — `s5k2xx` camera sensor driver base adapted for `S5K3L8` ([0033](patches/0033-media-i2c-add-s5k5e8-and-s5k3l8.patch), [0038](patches/0038-media-i2c-s5k2xx-lens-pm.patch)–[0039](patches/0039-media-i2c-s5k2xx-s5k3l8-1288x728.patch)).
- **Julien Stephan**, **Florian Sylvestre** & **Louis Kuo** — MediaTek ISP 3.0 (`mtk-seninf` / `mtk-camsv`) foundation ([0035](patches/0035-media-mediatek-isp30-mt8176.patch)).
- **Václav Pavlín (`vpavlin`)** ([vpavlin/mt8183-camera](https://github.com/vpavlin/mt8183-camera)) — `libcamera` SoftISP and camera-only PipeWire reference.

## License

- Kernel patches (`patches/`), Device Tree (`dts/`), `linux-xiaomi-cappu`, and `initramfs/`: **`GPL-2.0-only`** (see [LICENSE](LICENSE)). Individual upstream patches retain their original `SPDX-License-Identifier` and copyright headers (e.g. `GPL-2.0-only`, `GPL-2.0`, or `GPL-2.0-only OR BSD-2-Clause` for DT bindings).
- `mesa-patches/` and `device-xiaomi-cappu/` scripts/C code: **`MIT`**.
- `pmaports-overlay/device/testing/device-xiaomi-cappu/s5k3l8.yaml`: **`CC0-1.0`**.
- `firmware-xiaomi-cappu/`: packaging recipe (`APKBUILD`) plus **proprietary** Broadcom device-specific firmware files (`brcmfmac4356-sdio.txt`, `BCM4356A2.hcd`).
