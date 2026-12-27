# Nura Linux `v1.0-beta6` — Xiaomi Mi Pad 3 (`cappu`)

TWRP-flashable ROM for the **Xiaomi Mi Pad 3 (`cappu`, MT8176, PowerVR GX6250)** on mainline Linux `v7.4-rc7` (`#59`) and Mesa `26.3.2`.

> **Recovery:** [`twrp-3.7.0_11-0-cappu-r5`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r5) (`r4+` minimum for `zstd` + `sgdisk`).
> **Install:** Flash via `/tmp`, USB-OTG, or `adb sideload` — **do NOT install from Internal Storage**.
> **Default login:** `user` / PIN `123456` (change immediately with `passwd`).

## What's New in `v1.0-beta6`

- **Kernel `#59` (`v7.4-rc7`):** PowerVR GPU teardown/lost-device hardening, per-process DRM `fdinfo` memory stats, 1-dust init fix, `mtu3` USB gadget stop-state fix, `timer-mediatek` IRQ-ordering fix, and full `/boot` + modules sync.
- **Mesa `26.3.2` Performance & Memory Tuning:** Integrated 20 PowerVR/PCO/Zink optimizations (ALU/register improvements, pipeline/suballocator caching, Zink BO/slab trimming, linear window-sized images) — cuts 1080p video GPU IRQs by **~25 %** (`93.0 %` CPU idle on VP9), reduces idle GPU `Shmem` by **~36 MB** (up to **−47 MB** in playback), and improves `glmark2` by **+4.4 %**.
- **Video & System:** GStreamer `v4l2transform` YUV colorimetry/chroma-site fix; masked 3 unused Evolution background services.

## Key Features Included

- **Thermal & responsiveness:** `#58` `cpu-thermal` tuning (`200 ms` polling, balanced `2048:2048` A53/A72 weights), `uclamp` UI floor, and `lz4` `zram` (`50 %` RAM).
- **Hardware video:** Zero-copy DMABuf H.264/VP8/VP9 decode (`1080p30`) & H.264/VP8 encode, with Clapper/Pipeline `Rafostar/clapper#560` fix (`CLAPPER_SINK_IMPORTER_PATH`).
- **Update safety:** `20` packages pinned in `/etc/apk/world` and `deviceinfo_flash_kernel_on_update="false"`.
- **Hardware stack:** Dual cameras (`s5k3l8`/`s5k5e8`, SoftISP, contrast AF, `DebayerEGL`), `BCM4356` Wi-Fi (`SDR104`, `arpoe=0`) & BT with factory MACs, and SPM deep sleep (`~0.13 %/h`).
