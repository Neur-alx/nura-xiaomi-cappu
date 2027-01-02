# Nura Linux on Xiaomi Mi Pad 3 (`cappu`)

Mainline Linux (`v7.4-rc7`) port, native open-source **PowerVR Rogue GX6250 Vulkan 1.2** (Mesa `26.3.2`, no proprietary GPU userspace blobs), and Nura / postmarketOS overlay for the **Xiaomi Mi Pad 3 (`cappu`, MT8176)**.

> **Warning:** Stock Little Kernel (LK) has no `fastboot boot` and expects an Android v0 boot image without an MTK header (`mmcblk0p7`). Back up all partitions before flashing.

## Hardware Profile

- **SoC:** MediaTek MT8176 (4× Cortex-A53 @ `1.70 GHz` + 2× Cortex-A72 @ `2.11 GHz`)
- **GPU:** PowerVR Rogue GX6250 (`650 MHz`, Vulkan 1.2 + Zink `gles2` compositor default)
- **RAM:** 4 GiB (`3874 MiB` usable, `128 MiB` CMA)
- **Display:** Sharp `NT35523` Dual-DSI (`1536×2048`, M4U IOMMU)
- **Kernel:** Mainline `v7.4-rc7` (uncompressed `Image` < `28 MiB` LK limit)

## Status

| Area | Status | Notes |
| :--- | :--- | :--- |
| CPU / Thermal / `uclamp` | Working | 6-core SMP (`1.70 / 2.11 GHz`), `200 ms` thermal tuning, `uclamp` UI floor, `lz4` `zram` |
| Display & IOMMU | Working | Sharp `NT35523` dual-DSI (`1536×2048`), M4U IOMMU, MT8173 SMI QoS / OVL `smi_id_en` / RDMA direct-link ultra thresholds, `LP8556` backlight, `TPS65132` bias |
| GPU (PowerVR / Zink) | Working | Native PowerVR GX6250 Vulkan 1.2 + Zink (`gles2`), LLVM-free Gallium, `phoc-opaque`, DRM `fdinfo` |
| HW Video | Working | Zero-copy DMABuf H.264/VP8/VP9 decode (`1080p60`, underflow-free pre-/post-suspend), single-pass `GL_TEXTURE_2D` YUV lowering & `PVR_ASYNC_SUBMIT_DEPTH=1`, HLS `tsdemux` CC-padding fix, H.264/VP8 encode |
| Deep Sleep (`mem`) | Working | SPM suspend-to-RAM (`~0.13 %/h`); power key, RTC, Hall lid & keypad wake |
| Audio | Working | `RT5659` + dual `TFA9891` (DSP-bypass, safe `−12 dB` cap), headset jack & mic |
| Dual Camera & AF | Working | Front `s5k5e8` (`5 MP`) & rear `s5k3l8` (`13 MP`), `DW9763` VCM, `libcamera` SoftISP & contrast AF |
| Storage | Working | eMMC HS400 (`58.2 GiB`) with writeback throttling |
| Connectivity & USB-C | Working | `BCM4356` Wi-Fi (`SDR104`) & BT with factory MACs, `TUSB320` USB-C dual-role (host & gadget) |
| Power / Input / Sensors | Working | `MT6397` RTC/poweroff, `BQ24297` charger, `BQ27520` gauge, `FT5x46` touch, IMU/ALS & status LED |
| Recovery (TWRP) | Working | Dual-mode Android/Linux TWRP `r5` (`ext4`/`ext2`, `zstd`, USB SSH, 1-click return to Android) |

## Benchmarks (`v1.0-rc2` / `#61` Base)

| Benchmark | Result |
| :--- | :--- |
| `glmark2-es2-wayland` (`800×600`) | `282–286` (post-reboot, `0` GPU faults) |
| `Clapper` `1080p30` VP9 / H.264 | `93.0 %` idle (`87.3` GPU IRQs/s, `278 MB` Shmem) / `88.4 %` idle (`153.2` GPU IRQs/s) |
| `GNOME Web (Epiphany)` YouTube `1080p` | `85.9 %` CPU idle, `0` drops |
| `V4L2 HW Encode` | H.264 up to `1920×1088` & VP8 `1280×720` (`60/60` frames, 1st-frame IDR) |
| `Wi-Fi (SDR104)` / `Deep Sleep` | `67.5 Mbit/s` `scp` / `~0.13 %/h` drain |

## Quick Install

Recommended recovery: dual-mode **[`twrp-3.7.0_11-0-cappu-r5`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r5)**. Latest release: **[`v1.0-rc2`](https://github.com/Neur-alx/nura-xiaomi-cappu/releases/tag/v1.0-rc2)**.

1. Flash dual-mode TWRP `r5+` (minimum `r4` for `zstd` + `sgdisk`) and boot into recovery.
2. Flash via `adb sideload`, USB-OTG, or `/tmp` (`adb push <zip> /tmp/nura-install.zip`) — **do NOT install from Internal Storage**.
3. Reboot to system (root auto-resizes to ~54 GiB). Default user: **`user`** / PIN **`123456`** (change with `passwd`).

- **Debloated tablet image:** No phone/SMS/eSIM apps; `Clapper` as default video player; `Contacts`/`Calendar` removed alongside masked Evolution services; GNOME Software prefers native Alpine APKs with safe Flatpak fallback (`llvmpipe`); auto-rotation enabled.
- **Update safety:** `22` packages pinned in `/etc/apk/world` with `deviceinfo_flash_kernel_on_update="false"`.
- **Return to Android:** Boot TWRP, run `Wipe -> Format Data -> yes`, then flash or restore Android.

## Repository Layout

- `patches/` — Mainline `v7.4-rc7` kernel patch series (`69` patches, `0001`–`0078`)
- `mesa-patches/` — Mesa `26.3.2` PowerVR/Zink patches (`10` base + `25` `cappu-26.3/` + `20` `ryanabx-26.3/`; `staging-main/` holds `3` Mesa `main` fixes)
- `gst-patches/` — GStreamer `gst-plugins-good` & `gst-plugins-bad` patches (`6` patches: `MT21C` decode, HW encode, colorimetry, HLS `tsdemux` CC-padding)
- `libcamera-patches/` — `libcamera v0.8.0` patches (`3` patches: SoftISP/sensors, AF, `DebayerEGL`)
- `phoc-patches/` — `phoc-0.59.0` opaque-surface optimization (`1` patch)
- `wlroots-patches/` — `vulkan_read_pixels()` readback fallback (`wlroots!5609`, `1` patch)
- `pmaports-overlay/` — `device-`, `firmware-`, `linux-xiaomi-cappu`, and `mesa-vulkan-imagination-cappu`
- `dts/`, `kernel-config/`, `initramfs/` — `mt8176-xiaomi-cappu.dts`, `m1-cappu.fragment`, minimal bringup initramfs

## Credits

See [CREDITS.md](CREDITS.md) for full per-subsystem attribution.

- **Todd Chamberlain (`t-chamb`)** — MT8176/`cappu` bringup, dual-DSI/panel, audio, camera stack, Mesa `cappu-26.3/`, `phoc-opaque`, GStreamer HW encode.
- **Ryan Brue (`ryanabx`)** — MT8173/MT8176 power/SPM deep sleep, PowerVR kernel hardening & `fdinfo`, Mesa `ryanabx-26.3/`, GStreamer colorimetry fix, USB/timer fixes.
- **Icenowy Zheng & Frank Bouwer** — Upstream Mesa PowerVR fixes (WSI, subpass barriers, 2D view of 3D image).
- **Alex (`Neur-alx`)** — Port maintenance (`#52`–`#61`), PowerVR/Zink/GStreamer `MT21C` & `libcamera` AF/`DebayerEGL` work, MT8173 SMI/OVL/RDMA QoS, HLS `tsdemux` CC-padding fix, single-pass YUV lowering, async-submit depth cap, `vb2_dc` `dma_resv` sync, thermal/`uclamp`/Clapper fixes, update safety, packaging overlay & dual-mode TWRP.
- **Upstream projects** — Linux mainline, Mesa, GStreamer, `libcamera`, `wlroots`/Phosh, postmarketOS/Nura, TWRP.

## License

- Kernel patches (`patches/`), DTS (`dts/`), `linux-xiaomi-cappu`, `initramfs/`: **`GPL-2.0-only`** ([LICENSE](LICENSE)); upstream patches keep original headers.
- `mesa-patches/`, `wlroots-patches/`, `device-xiaomi-cappu/` scripts/C code: **`MIT`**.
- `gst-patches/`, `libcamera-patches/`: **`LGPL-2.1-or-later`**.
- `s5k3l8.yaml`, `s5k5e8.yaml`: **`CC0-1.0`**.
- `firmware-xiaomi-cappu/`: `APKBUILD` + proprietary Broadcom device files (`brcmfmac4356-sdio.txt`, `BCM4356A2.hcd`).
