# Nura Linux `v1.0-rc1` — Xiaomi Mi Pad 3 (`cappu`)

Release candidate TWRP-flashable ROM for the **Xiaomi Mi Pad 3 (`cappu`, MT8176, PowerVR GX6250)** on mainline Linux `v7.4-rc7` (`#60`) and Mesa `26.3.2` (`.55d2`/`.55e`).

> **Recovery:** [`twrp-3.7.0_11-0-cappu-r5`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r5) (`r4+` minimum for `zstd` + `sgdisk`).
> **Install:** Flash via `/tmp`, USB-OTG, or `adb sideload` — **do NOT install from Internal Storage**.
> **Default login:** `user` / PIN `123456` (change immediately with `passwd`).

## What's New in `v1.0-rc1`

- **Single-Pass YUV Video (`Mesa 26.3.2 .55e`):** Added system-wide `st/mesa` multi-plane YUV→RGB lowering for `GL_TEXTURE_2D` DMA-BUFs — fixes red-tint and eliminates the extra `glcolorconvert` pass across Clapper, Pipeline, and all GL/GTK4 video apps.
- **Smooth 1080p60 Pacing (`Mesa 26.3.2 .55d2`):** Per-queue `PVR_ASYNC_SUBMIT_DEPTH=1` in-flight ring cap (default `1`, configurable `0`–`4`; `PVR_ASYNC_SUBMIT=0` still forces sync) preventing unbounded GPU fence backlogs on sustained 1080p60 video.
- **Kernel `#60` (`vb2_dc` `dma_resv` Sync):** Shared per-buffer `dma_resv` on exported MMAP buffers in `videobuf2-dma-contig` with interruptible `DMA_RESV_USAGE_READ` wait (`100 ms`) on `vb2_dc_prepare()` before device DMA overwrite.
- **Clean Userspace:** Removed global `LD_PRELOAD=libpowervr-bigstack.so` (obsolete since Mesa `.55b` transfer-scratch fixes).
- **Video & Tablet Debloat:** Switched to **Clapper-only** (`video/*` MIME defaults via `/etc/xdg/mimeapps.list`, Phosh favorite updated, `clapper`/`clapper-libs` preinstalled with `Rafostar/clapper#560` importer workaround, removed crashing `showtime`); removed `gnome-contacts` and `gnome-calendar` to match the masked Evolution background services.
- **GNOME Software & Flatpak Safety:** Native Alpine APKs prioritized in GNOME Software (`packaging-format-preference=['apk', 'flatpak']`, full PowerVR Vulkan/Zink + HW video while respecting all `20` pins); hardened `/var/lib/flatpak/overrides/global` (`devices=!dri;`, `LIBGL_ALWAYS_SOFTWARE=1`, unset PowerVR/GSK host variables) so Flathub apps never hit unpatched Mesa/PowerVR mismatches.
- **Service & Build Hardening:** Auto-restart (`After=dbus.socket`, `Restart=always`, `RestartSec=2s`) for `obex.service` and `camera-wireplumber.service` across session/D-Bus restarts; `CONFIG_LOCALVERSION_AUTO=n` in kernel config.

## Verified Base (from `v1.0-beta6`)

- **Kernel `#60` (`v7.4-rc7`):** Includes all `#59` fixes (PowerVR teardown/lost-device hardening, per-process DRM `fdinfo`, `mtu3` USB gadget fix, `timer-mediatek` IRQ-ordering fix, thermal tuning `200 ms`/`2048:2048`, SPM deep sleep `~0.13 %/h`) plus `vb2_dc` `dma_resv` synchronization.
- **Mesa `26.3.2` (`.55d2` ICD / `.55e` Gallium):** `20` PowerVR/PCO/Zink optimizations plus `st/mesa` `GL_TEXTURE_2D` YUV lowering & per-queue async depth cap (smooth 1080p60 playback, `glmark2` `282–286`, `0` GPU faults); GStreamer `v4l2transform` YUV colorimetry/chroma-site fix (`.56`).
- **Update safety:** `20` packages pinned in `/etc/apk/world` and `deviceinfo_flash_kernel_on_update="false"`.
- **Hardware stack:** Dual cameras (`s5k3l8`/`s5k5e8`, SoftISP, contrast AF, `DebayerEGL`), `BCM4356` Wi-Fi (`SDR104`, `arpoe=0`) & BT with factory MACs, and `RT5659`/dual `TFA9891` audio.
