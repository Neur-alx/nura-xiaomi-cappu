# Nura Linux `v1.0-rc2` — Xiaomi Mi Pad 3 (`cappu`)

Release candidate TWRP-flashable ROM for the **Xiaomi Mi Pad 3 (`cappu`, MT8176, PowerVR GX6250)** on mainline Linux `v7.4-rc7` (`#61`), Mesa `26.3.2` (`.55d2`/`.55e`), and patched GStreamer `1.28.9` (`.56`/`.57`).

> **Recovery:** [`twrp-3.7.0_11-0-cappu-r5`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r5) (`r4+` minimum for `zstd` + `sgdisk`).
> **Install:** Flash via `/tmp`, USB-OTG, or `adb sideload` — **do NOT install from Internal Storage**.
> **Default login:** `user` / PIN `123456` (change immediately with `passwd`).

## What's New in `v1.0-rc2`

- **Kernel `#61` (Display Scanout & Suspend/Resume QoS):** MT8173 `mtk-smi` QoS (`SMI_BUS_SEL=0x101`, `SMI_L1_ARB=0x1b`, `SMI_L1ARB0..5`, `LARB0/1/4` `OSTDL` + `OSTDL_SOFT_EN` + `EMI_CON` + `VC_PRI_MODE`), `DISP_OVL0` `smi_id_en`, and `DISP_RDMA0` direct-link ultra/pre-ultra GMC + FIFO threshold (`434` slots) with W0C underflow clear — eliminates `DISP_RDMA0` FIFO underflows (`0` underflows, `FIFO_LOG 275–279`) and ~1-frame scanline glitches on 1080p60 HW video before and after `deep`-suspend/resume.
- **GStreamer `tsdemux` `.57` (`gst-plugins-bad`):** Handles `afc=3, adaptation_field_length=183` zero-payload continuity-counter padding packets used by YouTube HLS MPEG-TS streams — eliminates false `CONTINUITY: Mismatch` keyframe drops and scene-cut block artifacts across Pipeline, Clapper, and all GStreamer apps (`gst-plugins-bad` & `gst-plugins-bad-lang` pinned in `/etc/apk/world` for update safety, build-tree `RUNPATH` stripped).

## Verified Base (from `v1.0-rc1`)

- **Mesa `26.3.2` (`.55d2` ICD / `.55e` Gallium):** Single-pass `st/mesa` `GL_TEXTURE_2D` multi-plane YUV→RGB lowering, per-queue `PVR_ASYNC_SUBMIT_DEPTH=1` in-flight cap, `20` PowerVR/PCO/Zink optimizations (`glmark2` `282–286`, `0` GPU faults), and no global `LD_PRELOAD`.
- **Kernel `#60` base (`v7.4-rc7`):** `vb2_dc` shared `dma_resv` synchronization, PowerVR teardown/lost-device hardening, per-process DRM `fdinfo`, `mtu3` USB gadget fix, `timer-mediatek` IRQ ordering, thermal tuning (`200 ms`/`2048:2048`), and SPM deep sleep (`~0.13 %/h`).
- **GStreamer `v4l2transform` `.56` (`gst-plugins-good`):** YUV colorimetry and chroma-site preservation alongside `MT21C` decode and H.264/VP8 HW encode.
- **Tablet & Update Safety:** Clapper-only video stack (`Rafostar/clapper#560` importer workaround), GNOME Software `['apk', 'flatpak']` with hardened Flatpak software fallback, Evolution/Contacts/Calendar debloat, `obex`/`camera-wireplumber` auto-restart, `22` packages pinned in `/etc/apk/world`, and `deviceinfo_flash_kernel_on_update="false"`.
- **Hardware stack:** Dual cameras (`s5k3l8`/`s5k5e8`, SoftISP, contrast AF, `DebayerEGL`), `BCM4356` Wi-Fi (`SDR104`, `arpoe=0`) & BT with factory MACs, and `RT5659`/dual `TFA9891` audio.
