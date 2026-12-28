# Nura Linux `v1.0-rc1` — Xiaomi Mi Pad 3 (`cappu`)

Release candidate TWRP-flashable ROM for the **Xiaomi Mi Pad 3 (`cappu`, MT8176, PowerVR GX6250)** on mainline Linux `v7.4-rc7` (`#59`) and Mesa `26.3.2`.

> **Recovery:** [`twrp-3.7.0_11-0-cappu-r5`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r5) (`r4+` minimum for `zstd` + `sgdisk`).
> **Install:** Flash via `/tmp`, USB-OTG, or `adb sideload` — **do NOT install from Internal Storage**.
> **Default login:** `user` / PIN `123456` (change immediately with `passwd`).

## What's New in `v1.0-rc1`

- **Clean Userspace:** Removed global `LD_PRELOAD=libpowervr-bigstack.so` (obsolete since Mesa `.55b` transfer-scratch fixes).
- **Video & Tablet Debloat:** Switched to **Clapper-only** (`video/*` MIME defaults via `/etc/xdg/mimeapps.list`, Phosh favorite updated, `clapper`/`clapper-libs` preinstalled with `Rafostar/clapper#560` importer workaround, removed crashing `showtime`); removed `gnome-contacts` and `gnome-calendar` to match the masked Evolution background services.
- **GNOME Software & Flatpak Safety:** Native Alpine APKs prioritized in GNOME Software (`packaging-format-preference=['apk', 'flatpak']`, full PowerVR Vulkan/Zink + HW video while respecting all `20` pins); hardened `/var/lib/flatpak/overrides/global` (`devices=!dri;`, `LIBGL_ALWAYS_SOFTWARE=1`, unset PowerVR/GSK host variables) so Flathub apps never hit unpatched Mesa/PowerVR mismatches.
- **Service & Build Hardening:** Auto-restart (`After=dbus.socket`, `Restart=always`, `RestartSec=2s`) for `obex.service` and `camera-wireplumber.service` across session/D-Bus restarts; `CONFIG_LOCALVERSION_AUTO=n` in kernel config.

## Verified Base (from `v1.0-beta6`)

- **Kernel `#59` (`v7.4-rc7`):** PowerVR teardown/lost-device hardening, per-process DRM `fdinfo`, `mtu3` USB gadget fix, `timer-mediatek` IRQ-ordering fix, thermal tuning (`200 ms`, `2048:2048`), and SPM deep sleep (`~0.13 %/h`).
- **Mesa `26.3.2` (`.55b` ICD / `.55a` Gallium):** `20` PowerVR/PCO/Zink optimizations (YouTube `1080p60` `Shmem` ~`899 MiB`, `glmark2` `282–286`, `0` GPU faults); GStreamer `v4l2transform` YUV colorimetry/chroma-site fix (`.56`).
- **Update safety:** `20` packages pinned in `/etc/apk/world` and `deviceinfo_flash_kernel_on_update="false"`.
- **Hardware stack:** Dual cameras (`s5k3l8`/`s5k5e8`, SoftISP, contrast AF, `DebayerEGL`), `BCM4356` Wi-Fi (`SDR104`, `arpoe=0`) & BT with factory MACs, and `RT5659`/dual `TFA9891` audio.
