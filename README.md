# Nura Linux on Xiaomi Mi Pad 3 (`cappu`)

Mainline Linux (`v7.4-rc7`) port, Device Tree, native open-source **PowerVR Rogue GX6250 Vulkan 1.2** (Mesa `powervr` + kernel `drm/imagination`, **no proprietary userspace GPU blobs**), GStreamer `MT21C`, `libcamera` SoftISP, and Nura / postmarketOS packaging overlay for the **Xiaomi Mi Pad 3 (`cappu`, MediaTek MT8176)**.

> **Warning:** Stock Little Kernel (LK) does not support `fastboot boot` and expects a standard Android v0 boot image without an MTK header (`mmcblk0p7`). Back up all partitions and keep recovery ready before flashing.

## Hardware Profile

- **SoC:** MediaTek MT8176 (4× Cortex-A53 @ `0.51–1.70 GHz` + 2× Cortex-A72 @ `0.51–2.11 GHz`)
- **GPU:** PowerVR Rogue GX6250 (`13000000.gpu`, `650 MHz`, `rogue_4.40.2.51_v1.fw`, `DA9212` supply) — **native open-source Vulkan 1.2** (Mesa `powervr` + `drm/imagination`, no proprietary userspace blobs); Wayland compositor (`phoc`/`wlroots`) defaults to `WLR_RENDERER=gles2` (OpenGL ES 3.1 / OpenGL 3.2 via Zink; direct Vulkan renderer also supported), HW video via zero-copy DMABuf
- **RAM:** 4 GiB (`3874 MiB` usable, `128 MiB` CMA)
- **Display:** Sharp `NT35523` Dual-DSI (`1536×2048`, `mediatek-drm` `UFO_LR` + `DISP_SPLIT1`, M4U IOMMU)
- **Kernel:** Mainline `v7.4-rc7` (uncompressed `Image` must stay under the `28 MiB` LK limit; `CONFIG_CMDLINE_FORCE=y`)

## Status

| Area | Status | Notes |
| :--- | :--- | :--- |
| CPU / Thermal / `uclamp` | Working | 6-core SMP (`mtk-cpu-mtcmos`, `mtk-cpufreq` `schedutil`); tuned `cpu-thermal` (`4000 mW`, `78 °C` passive trip, `#58`: `200 ms` polling & balanced A53/A72 weights `2048`/`2048` via `patches/0066`); `uclamp.min` (`666` / `65 %`) active across `phoc`, `phosh`, and apps (`clampazzo` `CPUWeight=100` drop-ins masked); `lz4` `zram` (`50 %` RAM), `vm.swappiness=100`, `vm.page-cluster=0` |
| Display & IOMMU | Working | Dual-DSI Sharp `NT35523` (`1536×2048`), M4U IOMMU (`enable_4GB=1`), `LP8556` backlight, `TPS65132` bias |
| GPU (PowerVR / Zink) | Working | Native PowerVR GX6250 Vulkan 1.2 + Zink (`WLR_RENDERER=gles2` default) with `mesa-patches/` (WSI, subpass barriers, deferred VMA unmap, CSB recycle pool, `0007` GX6250 conformant gate, `0008` Zink shadow blit fix), `mesa-patches/cappu-26.3/` (`0001`–`0027`, excluding Android-only `0003`; `0024` is carried as `mesa-patches/0008`), LLVM-free `19 MB` `libgallium`, `phoc-patches/0001` opaque-surface optimization, and `wlroots!5609` readback fallback |
| HW Video (H.264 / VP8 / VP9) | Working | `mtk-vpu` + `mtk-vcodec` + `gst-patches/` `MT21C` zero-copy DMABuf bridge (`v4l2*decraw ! v4l2convert`, with `class_data` UAF fix in `0001`); Clapper/Pipeline `Rafostar/clapper#560` fix via `CLAPPER_SINK_IMPORTER_PATH` (symlink to `libgstclapperglimporter.so` only); verified 1080p30 playback in Epiphany, Showtime, and Clapper. HW encode: `v4l2h264enc` up to `1920×1088` `High@L4.2` (`60/60`, first-frame IDR) and `v4l2vp8enc` up to `1280×720` via `gst-patches/0003`–`0004` |
| Deep Sleep (`mem`) | Working | MT8176 SPM suspend-to-RAM (`s2idle [deep]`, 4 GiB DRAM remap); ~`0.13 %/h` drain; wake via power key, RTC alarm, Hall lid (`SW_LID`, `150 ms` debounce via `patches/0065`, `logind` suspend via `90-xiaomi-cappu-lid.conf`), keypad |
| Audio | Working | `mt8173-cappu` (`RT5659` + dual `TFA9891` at `i2c6 0x1b`/`0x34`/`0x37`), DSP-bypass speaker safety cap (boost disabled, kernel `DAC1 <= 143` / `−12 dB`, UCM default `135` / `−15 dB`), headset jack, internal analog mic (`IN3`/`MICBIAS2`), UCM2 (`cappu.conf` / `HiFi.conf`) |
| Dual Camera & AF | Working | Front `s5k5e8` (5 MP: `2592×1944` / `1296×972` @ `30 fps`) + rear `s5k3l8` (13 MP: `4208×3120` @ `30`/`15 fps`, `2048×1536` @ `30 fps`), `DW9763` VCM (`i2c3 0x0e`), `phy-mtk-mipi-csi-mt8173` / `seninf-mt8173` / `camsv-mt8173` (1- & 2-pixel modes), `libcamera v0.8.0` SoftISP (`s5k3l8.yaml` + `s5k5e8.yaml`, contrast AF via `0002`, 14-bit unpacked Bayer `DebayerEGL` via `0003`, default `mode: cpu`) |
| Storage | Working | eMMC HS400 (`mmc0`, 58.2 GiB), `CONFIG_BLK_WBT=y` + `CONFIG_BLK_WBT_MQ=y` (`wbt_lat_usec=2000`) |
| Connectivity & USB-C | Working | `BCM4356/2` SDIO Wi-Fi (**`SDR104` `200 MHz` + `host-wake` OOB IRQ `GPIO 30`**, `arpoe=0` cold-ARP fix via `patches/0064` + `90-xiaomi-cappu-brcmfmac.conf`, `nvdata` factory MACs via `cappu-factory-mac`) + Bluetooth `hci0` (`UART1`, `CONFIG_BT_LE=y`, `/dev/rfkill`-safe `cappu-btaddr`, `obex.service` active on user D-Bus), `TUSB320` USB-C dual-role (`extcon0`), `mtu3` USB gadget & `xhci-mtk` USB host (`u3p/u2p-dis-msk`, `eye-vrt=4`/`eye-term=1`) |
| Power / RTC / Input / Sensors | Working | `MT6397` poweroff & 32 kHz RTC, `mtk_wdt` reboot + `suspend_guard`, `BQ24297` charger + guard timer, `BQ27520` fuel gauge, `FT5x46` touch + capacitive keys, `BMI160`/`AK09916` (`mount-matrix`), `CM3232`, `ktd2026` white status LED (`white:status`), `vgp4=1.8 V`/`vgp6=3.3 V` |
| Recovery (TWRP) | Working | Dual-mode Android/Linux **TWRP `r5`** (`ext4`/`ext2` `fuse2fs` + `e2fsck-147` fallback, `zstd` + `sgdisk`, MTP/backup/restore, USB rescue SSH, 1-click return to Android) |

**Known limits:**
- SoftISP GPU debayering (`DebayerEGL` 14-bit unpacked Bayer, `libcamera-patches/0003`) is supported, while `/etc/libcamera/configuration.yaml` stays on `mode: cpu` by default (faster on full rear resolution: `~7.5 fps` vs. `~5.0 fps` at `4208×3120`, `~15–30 fps` vs. `~10–30 fps` at `2048×1536`, `~29.9 fps` at front `1296×972`).
- VPU firmware `1.2.0` has a hardware/firmware limit for VP8 decoding above `1024 px` width when a segment map is reused across frames.
- **Speaker safety:** `tfa989x` runs both `TFA9891` amplifiers in DSP-bypass without stock speaker protection; the boost converter stays disabled and `DAC1 Playback Volume` is kernel-capped at `143` (`−12 dB`; UCM default `135` / `−15 dB`). Keep `STO2 ADC Boost Gain Volume` at `0`.
- **Browser video / `Shmem`:** YouTube auto-negotiates `1080p60` (`60000/1001`) on high-frame-rate videos in Epiphany (`webkit2gtk-6.0 2.54.4-r1`), which drives `~1000` GPU IRQs/s and `~1.8–1.9 GiB` `Shmem` (select `30 fps` in the player UI if needed).
- **Bluetooth OBEX:** `obex.service` is active on the user D-Bus (`org.bluez.obex`), though the `00001105` (OBEX Object Push) UUID was not listed in `bluetoothctl show` after the `#57` reboot and remains to be re-verified.

## Benchmarks & Hardware Video

Measured on live hardware (mainline `v7.4-rc7`, Mesa `26.3.2`, no proprietary GPU userspace blobs):

- **GPU / Graphics** (PowerVR Vulkan 1.2 + Zink, `libgallium` `19 MB` LLVM-free):
  - `glmark2-es2-wayland` (`--size 800x600`, `-b build -b texture`, `WLR_RENDERER=gles2`): **Score `285`** (`build` `317 FPS` / `texture` `256 FPS`) on `#55` / Mesa `.54` (`199` on `#54` / Mesa `.53`; `105` on `#53` / Mesa `.52` baseline), `0` GPU faults.
- **Wi-Fi** (`BCM4356/2` SDIO `SDR104` `200 MHz` + OOB `host-wake` IRQ):
  - `scp` throughput: **`67.5 Mbit/s`**.
- **Hardware Video Decoding** (`mtk-vcodec` + `mtk-mdp` zero-copy DMABuf):
  - Raw V4L2 M2M (`720p30` H.264 → `MT21C` → `NM12` DMABuf): **`122.1 fps`**, `0` IOMMU faults.
  - GStreamer `v4l2h264dec` (`1080p30` H.264 High@L4.1, DMABuf → `NV12`/`I420`): **`47.4–47.8 fps`** (with `glimagesink`: **`45 %` CPU** vs. `174 %` software decode — **8× less user CPU**).
  - GStreamer `v4l2vp9dec` (`DMABuf → GLMemory`): `240p`–`480p` (`854×480` cropped) & `1080p` (`1920×1080`) all zero-copy (`0` faults).
  - **Clapper / Pipeline (`#58`, `CLAPPER_SINK_IMPORTER_PATH`, `DirectDmabuf` `1080p30`, `0` crashes):**
    - VP9 (`v4l2vp9dec0`): **`93.5 %` CPU idle**, `33–39` GPU IRQs/s, `30.4` vcodec IRQs/s, `393 MB` `Shmem`.
    - H.264 (`v4l2h264dec0`): **`88.3 %` CPU idle**, `30.0` vcodec IRQs/s, `393 MB` `Shmem`.
  - **GNOME Web (Epiphany, `#57` / Mesa `.54` / `WLR_RENDERER=gles2`, `webkit2gtk-6.0 2.54.4-r1`, `Dmabuf Passthrough` `DMA_DRM`/`YU12`, with `uclamp`/`zram`/debloat tuning):**
    - Live YouTube **`1080p`** (smooth playback, all UI/browser processes on A72 via `eff_uclamp=666/1024`): **`85.9 %` CPU idle** (`usr 6.4 %`, `sys 5.7 %`, `irq 1.6 %`, `sirq 0.3 %`, `iow 0.0 %`), `vcodec 65.6/s`, `vpu 191.8/s`, `ovl 60.0/s`, **`gpu 321.2/s`**, `Shmem 1305 MB` flat, `MemAvailable 983–1020 MB`, `SwapUsed 64 MB` (`lz4`), `WebKitWebProcess 43.0 %` / `phoc 11.8 %` / `epiphany 6.2 %`, `0` `dmesg` errors (`cpu-thermal 80.2 °C`).
    - Local `1080p30` H.264: **`~29.9 fps`** (after a one-time `t ≈ 2.35 s` loop reset), **`0` dropped**, `89.4 %` CPU idle, `119.0` GPU IRQs/s (`WEBKIT_GST_DMABUF_SINK_DISABLED=1` worsens this to `294.7` GPU IRQs/s / `78.9 %` idle).
    - Local `1080p30` VP9: **`29.7 fps`**, **`0` dropped**, `84.9 %` CPU idle, `264.1` GPU IRQs/s (vs. software VP9: `18.5 fps`, `29` dropped, `63.1 %` idle, `622.6` GPU IRQs/s).
    - *(Before `clampazzo`/`zram`/debloat fix, live YouTube MSE `mlguGHEeVO0` at `1080p60` `60000/1001` drew `gpu 1001.0/s`, `Shmem 1834–1931 MB`, and `66.8 %` CPU idle; earlier pre-`beta3` baseline on Mesa `.51` / `WLR_RENDERER=vulkan` / `ZINK_DEBUG=rp`: `1080p` `0` dropped / `79.9 %` CPU idle, `720p60` fullscreen `78.3 %` CPU idle.)*
- **Hardware Video Encoding** (`mtk-vcodec-enc` + `gst-patches/0003`–`0004`):
  - `v4l2h264enc`: `1280×720`, `1408×1056`, and `1920×1088` `High@L4.2` — **`60/60` frames** with IDR in frame 1.
  - `v4l2vp8enc`: `1280×720` — **`60/60` frames**.

## Quick Install

Recommended recovery: dual-mode **[`twrp-3.7.0_11-0-cappu-r5`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r5)** (adds the `ext2`/`ext4` `fuse2fs` + `e2fsck-147` fallback for `/linux_boot` and Linux rootfs mounts). Latest published ROM tag: **[`v1.0-beta5`](https://github.com/Neur-alx/nura-xiaomi-cappu/releases/tag/v1.0-beta5)**.

1. Flash dual-mode TWRP (`r5` recommended; minimum `r4` for `zstd` + `sgdisk`) and boot into recovery.
2. Install via `adb sideload`, USB-OTG, or `/tmp` (`adb push <zip> /tmp/nura-install.zip`, then Install from `/tmp`) — **do NOT install from Internal Storage** (`/linux_root` / `/sdcard`), as TWRP keeps the ZIP open on `userdata`.
3. Reboot to system. Default user is **`user`** (PIN **`123456`** — change immediately with `passwd`).

- **Tablet image:** Debloated out of the box (no phone/SMS/eSIM apps; `ModemManager`, `tuned`, `cups`, `fbd-alert-slider`, unused `gsd-*`, and `Evolution-alarm-notify`/`localsearch-3`/`geoclue-demo-agent` autostart disabled), `ShowStatus=error`, GNOME Web (Epiphany) instead of Firefox, Showtime video player, and auto-rotation enabled by default.
- **Pinned packages (`/etc/apk/world`) & update safety:** 20 packages are pinned to protect against accidental overwrites or ABI mismatches during `apk upgrade` (`device-xiaomi-cappu`, `firmware-xiaomi-cappu`, `linux-xiaomi-cappu`, `gst-plugins-good`, `gst-plugins-good-lang`, `libcamera`, `libcamera-gstreamer`, `libcamera-ipa`, `libcamera-tools`, `mesa`, `mesa-dri-gallium`, `mesa-egl`, `mesa-gbm`, `mesa-gl`, `mesa-gles`, `mesa-vulkan-imagination`, `phoc`, `phoc-lang`, `phoc-schemas`, `spirv-tools`). `deviceinfo_flash_kernel_on_update="false"` is set explicitly, and `/boot` (including `/boot/dtbs/mediatek/mt8176-xiaomi-cappu.dtb` and `/boot/config-7.4.0-rc7`) is synchronized to `#58`.
- **Auto-resize:** Root partition expands to fill `userdata` (~54 GiB) on first boot.
- **Rescue SSH:** Available over USB gadget in TWRP (standard Nura/postmarketOS USB networking).
- **Return to Android:** Boot TWRP and run `Wipe -> Format Data -> yes` (zaps the Linux GPT), then flash or restore Android.

## Repository Layout

- `patches/` — Mainline `v7.4-rc7` kernel patch series (`0001`–`0066`, `57` patches)
- `dts/` — `mt8176-xiaomi-cappu.dts` Device Tree source
- `kernel-config/` — `m1-cappu.fragment` kernel config fragment
- `mesa-patches/` — PowerVR GX6250 Vulkan & Zink patches for Mesa `26.3.2` (`8` base patches; `cappu-26.3/` holds `25` patches: `0001`–`0027` from `cappu-26.3`/`cappu-26.3.3`, excluding Android-only `0003` and `0024` which is carried as `0008`; `staging-main/` holds Mesa `main` PDSC fixes)
- `gst-patches/` — GStreamer `gst-plugins-good` patches (`4` patches: `MT21C` zero-copy decode + V4L2 H.264/VP8 HW encode)
- `libcamera-patches/` — `libcamera v0.8.0` patches (`0001`–`0003`: SoftISP/sensors, lens control & contrast AF, 14-bit unpacked Bayer `DebayerEGL`)
- `phoc-patches/` — `phoc-0.59.0` patch (`0001-render-draw-opaque-surfaces-without-blending.patch` opaque-surface optimization)
- `wlroots-patches/` — `vulkan_read_pixels()` `HOST_VISIBLE | HOST_COHERENT` fallback (`wlroots!5609`)
- `pmaports-overlay/` — `device-xiaomi-cappu`, `firmware-xiaomi-cappu`, `linux-xiaomi-cappu`, and `mesa-vulkan-imagination-cappu`
- `initramfs/` — Minimal bringup initramfs

## Credits

See [CREDITS.md](CREDITS.md) for the full per-subsystem attribution.

- **Todd Chamberlain (`t-chamb`)** — Mi Pad 3 (`cappu`) / MT8176 mainline bringup, dual-link DSI & `NT35523` panel, initial DTS, audio (`mt8173-cappu`, `tfa989x`), camera kernel stack (`phy-mtk-mipi-csi-mt8173`, `seninf-mt8173`, `camsv-mt8173`, `s5k3l8`, `s5k5e8`), `vpu`/`vcodec`/`mdp`/runtime fixes, `#53`–`#55` media/DRM/PowerVR/watchdog fixes (`patches/0057`, `0059`–`0063`), GStreamer V4L2 HW encode patches (`gst-patches/0003`–`0004`), Mesa `cappu-26.3/` PCO/PowerVR fixes, `phoc-patches/0001`, and `libcamera` SoftISP sensor support.
- **Frank Bouwer** — `mesa-patches/cappu-26.3/0025` (`pvr`: fix creating a 2D view on a 3D image).
- **Ryan Brue (`ryanabx`)** — MT8173/MT8176 power, SPM deep sleep, PowerVR PM/hardening, FHCTL, RTC, USB, and `vcodec`/`mdp` fixes.
- **Icenowy Zheng** — Upstream Mesa PowerVR MRs `!46452` (WSI storage mask) and `!47573` (subpass external barriers).
- **Upstream camera & media contributors** — `s5k3m5.c` sensor driver template (Linaro Ltd.), MediaTek GPL sensor register tables (`s5k3l8mipiraw`, `s5k5e8yxmipiraw`), `timer-mediatek`, and `vcodec`/`mdp` foundations, plus `vpavlin/mt8183-camera` SoftISP / camera-only PipeWire/WirePlumber reference.
- **Upstream projects** — Linux mainline, Mesa 3D, GStreamer, `libcamera`, `wlroots`/Phosh, postmarketOS/Nura, and TWRP.
- **This port (Alex Novak)** — PowerVR DRM/CSB/Zink fixes, GStreamer `MT21C` zero-copy bridge, `wlroots!5609`, `s5k3l8`/`s5k5e8` resume guard, `mtk_mdp_comp` PM fix, `DW9763` VCM, thermal/`uclamp` tuning, `#53`–`#57` DTS/Wi-Fi `SDR104`/`arpoe=0`/USB-host/OTG-guard/`CONFIG_BT_LE=y`/`SW_LID` debounce updates, `nvdata` factory MAC loader, `/dev/rfkill`-safe `cappu-btaddr`, `libcamera-patches/0002`–`0003`, `s5k5e8.yaml`, 2 A USB-C charger guard, packaging overlay, and dual-mode TWRP integration.

## License

- Kernel patches (`patches/`), DTS (`dts/`), `linux-xiaomi-cappu`, and `initramfs/`: **`GPL-2.0-only`** ([LICENSE](LICENSE)); upstream patches retain their original headers.
- `mesa-patches/`, `wlroots-patches/`, and `device-xiaomi-cappu/` scripts/C code: **`MIT`**.
- `gst-patches/` and `libcamera-patches/`: **`LGPL-2.1-or-later`** (matching upstream projects).
- `s5k3l8.yaml`, `s5k5e8.yaml`: **`CC0-1.0`**.
- `firmware-xiaomi-cappu/`: `APKBUILD` + proprietary Broadcom device-specific files (`brcmfmac4356-sdio.txt`, `BCM4356A2.hcd`).
