# Credits & Attribution

This port builds on extensive upstream and community work. External contributions are grouped by subsystem below and clearly separated from changes authored for this port.

## Kernel (`v7.4-rc7` / MT8176 `cappu`)

### External Contributors

- **Todd Chamberlain (`t-chamb`)** — [`t-chamb/linux`](https://github.com/t-chamb/linux), [`t-chamb/mipad3-mainline`](https://github.com/t-chamb/mipad3-mainline)
  - Mi Pad 3 (`cappu`) / MT8176 base bringup and initial `mt8176-xiaomi-cappu.dts`
  - `mtk-cpu-mtcmos` MT8176 support, `pmdomain` handover, `mediatek-drm` `DISP_SPLIT` / `UFO_LR`, dual-link `mtk_dsi`, Sharp `NT35523` panel driver (`patches/0008`–`0018`)
  - MT8176 audio (`mt8173-cappu`, `tfa989x`), camera stack (`phy-mtk-mipi-csi-mt8173`, `seninf-mt8173`, `camsv-mt8173`, `s5k3l8`, `s5k5e8`, `mt8173.dtsi`), `vpu`/`vcodec`/`mdp`/`videobuf2`, and runtime/PM/panel/sensor/USB/watchdog fixes (`patches/0049`–`0052`, `0057`)
  - `#54`–`#55` fixes (`patches/0059`–`0063`): `drm/mediatek` OVL top-byte plane alpha, premultiplied blending on MT8173, `1×1` minimum framebuffer size, `mtk-vcodec-dec` default visible compose rect, and `drm/imagination` CCCB fence reference under job lock
- **Ryan Brue (`ryanabx`)** — [`ryanabx/linux` (`ryanabx/devices/amazon-suez`)](https://github.com/ryanabx/linux/tree/ryanabx/devices/amazon-suez), [`ryanabx/pmaports`](https://github.com/ryanabx/pmaports)
  - MT8173/MT8176 pinctrl, USB `mtu3`, PSCI/CPU MTCMOS power sequencing (`patches/0004`–`0007`)
  - PowerVR `mfgtop`, firmware IRQ wait, queue lock, system-sleep PM, reset/close hardening (`patches/0020`–`0022`, `0031`, `0044`)
  - `fhctl` DDS mask, `mt6397` 32 kHz RTC clock, MT8176 SPM suspend-to-RAM (`patches/0026`, `0028`, `0032`)
  - `vcodec`/`mdp`, `mtu3` suspend, and `timer-mediatek` fixes (`patches/0045`–`0047`)
  - `#59` fixes (`patches/0067`–`0076`): `mtu3` gadget stop state, `drm/imagination` `fdinfo` memory stats, lost-device/teardown/PM/watchdog hardening, `default_dusts_num_init`, and `timer-mediatek` stop-before-enable-irq
  - Userspace tuning ideas: Evolution user service masks (`evolution-{source-registry,addressbook-factory,calendar-factory}.service`)
- **Youngjoon Lee** — MT8173 `vcodec`/`mdp` fixes included in `patches/0045`
- **Chen-Yu Tsai** — `timer-mediatek` `sched_clock` guard patch included in `patches/0047`
- **Linaro Ltd.** — `s5k3m5.c` sensor driver template followed by `s5k3l8` and `s5k5e8` (`patches/0050`)
- **MediaTek GPL vendor drivers** — stock sensor register tables (`s5k3l8mipiraw`, `s5k5e8yxmipiraw`) and MT8365 CAMSV reference (`0x80000080`, `patches/0050`)

### Authored for This Port (Alex Novak)

- Bringup, watchdog, timer, IOMMU/M4U handover, `MT6397` poweroff, `TUSB320` USB-C fix, `mtk-vpu` MD32 SRAM power-on, `DW9763` VCM (`dw9714`), `mtk-socinfo` MT8176, `edt-ft5x06` virtual keys, `SENINF` MCLK provider, `s5k3l8`/`s5k5e8` `powered` resume guard, `mtk_mdp_comp` `pm_runtime` fix, and `#52` `vcodec`/`vpu`/`mdp`/`mtu3` fixes (`patches/0001`–`0003`, `0019`, `0025`, `0029`–`0030`, `0036`–`0037`, `0040`–`0043`, `0053`–`0056`)
- `mt8176-xiaomi-cappu.dts` thermal tuning (`cpu-thermal` `sustainable-power`, passive trip, A53/A72 weights), `DW9763` `lens-focus`, `edt-ft5x06` panel follower, `#53` Wi-Fi SDR104/OOB IRQ, USB host/eye-vrt, sensor `mount-matrix`, white status LED, `vgp4`/`vgp6` pinning (`patches/0058`), and kernel config fragment (`kernel-config/m1-cappu.fragment`)
- `#54`–`#58` fixes: `CONFIG_BLK_WBT=y`/`CONFIG_BLK_WBT_MQ=y` (`wbt_lat_usec=2000`), `brcmfmac` `arpoe=0` module parameter (`patches/0064`) + `90-xiaomi-cappu-brcmfmac.conf` cold-ARP fix, `CONFIG_BT_LE=y`, `SW_LID` `150 ms` debounce (`patches/0065`) + `90-xiaomi-cappu-lid.conf`, `cpu-thermal` `200 ms` polling & balanced `2048:2048` cooling weights (`patches/0066`), `obex.service` enablement, `nvdata` factory Wi-Fi/BT MAC loader (`cappu-factory-mac`), and `/dev/rfkill`-safe `cappu-btaddr`

## Mesa (PowerVR GX6250 Vulkan & Zink)

### External Contributors

- **Icenowy Zheng** — Upstream Mesa merge requests:
  - `mesa-patches/0001-pvr-mr46452-wsi-mask-storage.patch` (MR `!46452`: WSI image usage override to mask `STORAGE`)
  - `mesa-patches/0002-pvr-mr47573-subpass-external-barriers.patch` (MR `!47573`: `VK_SUBPASS_EXTERNAL` begin/end barrier handling)
- **Frank Bouwer** — `mesa-patches/cappu-26.3/0025-pvr-fix-creating-a-2d-view-on-3d-image.patch` (`pvr`: fix creating a 2D view on a 3D image)
- **Todd Chamberlain (`t-chamb`)** — [`t-chamb/mesa`](https://github.com/t-chamb/mesa) (`cappu-26.3`, `cappu-26.3.3`, `pvr-gx6250-pdsc-fixes`)
  - PowerVR GX6250 / PCO bringup, explicit multi-planar DRM format modifiers, SLC MCU store-through, triangle merging, translucent/early-fragment/alpha-to-coverage/ISP feedback fixes, UBO shared-register preloading, and transfer PBE / multi-pass submit fixes (`mesa-patches/cappu-26.3/0001`–`0023`, `0026`–`0027`; upstream `0024` is carried as `mesa-patches/0008`, `0003` is Android-only)
  - Staged Mesa `main` PDSC fixes in `mesa-patches/staging-main/` (`03d89a8`, `bc5cf04`, `c1c86c6`)
- **Ryan Brue (`ryanabx`)** — [`ryanabx/pmaports`](https://github.com/ryanabx/pmaports) (`temp/mesa`)
  - 20 PowerVR / PCO / Zink patches in `mesa-patches/ryanabx-26.3/` (`0004`, `0007`, `0009`–`0011`, `0015`, `0018`–`0021`, `0023`, `0025`–`0027`, `0029`, `0030`, `0032`, `0034`, `0039`, `0062`; `0015`, `0019`, `0023`, `0025`, `0030`, `0034`, `0039` rebased onto Mesa `26.3.2` + `cappu-26.3`)

### Authored for This Port (Alex Novak)

- `mesa-patches/0003-pvr-formats-expose-linear-filter-for-dmabuf.patch` — linear filtering feature bit for imported dmabufs
- `mesa-patches/0004-pvr-drm-deferred-fenced-vma-unmap.patch` — deferred fenced DRM VMA unmap and BO release ([`Neur-alx/mesa`](https://gitlab.freedesktop.org/Neur-alx/mesa/-/tree/pvr-defer-vma-unmap))
- `mesa-patches/0005-pvr-queue-treat-none-signal-stagemask-as-all-bits.patch` — `VK_PIPELINE_STAGE_2_NONE` signal `stageMask` fix for `wlroots`
- `mesa-patches/0006-pvr-csb-add-fenced-bo-recycle-pool.patch` — fenced CSB BO recycle pool
- `mesa-patches/0007-pvr-enable-gx6250-without-broken-driver-env.patch` — device-package-only GX6250 (`4.40.2.51`) conformant gate entry
- `mesa-patches/0008-zink-prevent-attachment-shadow-blit-recursion.patch` — Zink attachment shadow blit recursion fix

## GStreamer (`gst-plugins-good`)

### External Contributors

- **Todd Chamberlain (`t-chamb`)** — [`t-chamb/mipad3-mainline`](https://github.com/t-chamb/mipad3-mainline) (`ubuntu/gst-plugins-good/patches/`)
  - `gst-patches/0003-v4l2-size-each-plane-s-memory-at-the-plane-size.patch` — size each multi-plane memory at `plane_size` to prevent out-of-bounds writes on `mtk-vcodec-enc` padding
  - `gst-patches/0004-v4l2videoenc-ask-for-the-stream-header-with-the-first-frame.patch` — use `V4L2_MPEG_VIDEO_HEADER_MODE_JOINED_WITH_1ST_FRAME` when supported so the first IDR frame is not dropped
- **Ryan Brue (`ryanabx`)** — [`ryanabx/pmaports`](https://github.com/ryanabx/pmaports) (`temp/gst-plugins-good/0008`)
  - `gst-patches/0005-v4l2transform-keep-colorimetry-and-chroma-site.patch` — keep YUV colorimetry and chroma-site metadata across `v4l2transform`

### Authored for This Port (Alex Novak)

- `gst-patches/0001-v4l2-add-mt21c-support.patch` — `video/x-mtk-mt21c` caps and `v4l2*decraw ! v4l2convert` autoplugging bin
- `gst-patches/0002-v4l2-mt21c-import-padded-dimensions.patch` — preserve visible crop when importing tiled `MT21C` DMABufs

## `libcamera` (`v0.8.0` SoftISP)

### External Contributors

- **Todd Chamberlain (`t-chamb`)** — [`t-chamb/mipad3-mainline`](https://github.com/t-chamb/mipad3-mainline) (`android/source-patches/hardware-libcamera.commits`)
  - `libcamera-patches/0001-mipad3-cappu-softisp-sensors.patch` — unpacked 14-bit Bayer, `mtk-seninf` SoftISP enablement, `TestPatternMode`, `S5K3L8`/`S5K5E8` properties and helpers, NV12 CPU debayer with 64-byte alignment, `FrameBuffer` metadata initialization, and cancelled/error request handling
- **Václav Pavlín (`vpavlin`)** — [`vpavlin/mt8183-camera`](https://github.com/vpavlin/mt8183-camera) — SoftISP and camera-only PipeWire/WirePlumber reference

### Authored for This Port (Alex Novak)

- Adaptation of `libcamera-patches/0001-mipad3-cappu-softisp-sensors.patch` to `libcamera v0.8.0` and device-specific tuning (`s5k3l8.yaml`, `s5k5e8.yaml` — both `CC0-1.0`, camera-only PipeWire/WirePlumber units)
- `libcamera-patches/0002-softisp-simple-add-lens-control-and-contrast-af.patch` (`sensor_->focusLens()` helper + contrast AF settling/fine-lock tuning for `DW9763`)
- `libcamera-patches/0003-softisp-debayer-egl-add-14-bit-unpacked-bayer.patch` (14-bit unpacked Bayer `DebayerEGL` GPU debayering support)

## `phoc` / `wlroots` / Compositor

### External Contributors

- **Todd Chamberlain (`t-chamb`)** — `phoc-patches/0001-render-draw-opaque-surfaces-without-blending.patch` (opaque-surface draw-without-blending optimization)

### Authored for This Port (Alex Novak)

- Packaging/integration of `phoc-patches/0001-render-draw-opaque-surfaces-without-blending.patch` for `phoc-0.59.0`
- `wlroots-patches/` — `vulkan_read_pixels()` `HOST_VISIBLE` fallback for PowerVR GX6250 ([`wlroots!5609`](https://gitlab.freedesktop.org/wlroots/wlroots/-/merge_requests/5609))

## TWRP & Packaging Overlay

### External Projects

- **Team Win Recovery Project (TWRP)** — recovery base (`android-11`)
- **postmarketOS / Nura Linux / Alpine Linux** — packaging framework, Phosh/Phoc stack, firmware distribution (`firmware-powervr-gx6250`, `linux-firmware-brcm`, `linux-firmware-mediatek`)
- **`e2fsprogs`** — `fuse2fs` and `e2fsck-147` used in dual-mode recovery

### Authored for This Port (Alex Novak)

- `pmaports-overlay/` (`device-xiaomi-cappu`, `firmware-xiaomi-cappu`, `linux-xiaomi-cappu`, `mesa-vulkan-imagination-cappu`), runtime environment, update-safe `CLAPPER_SINK_IMPORTER_PATH` workaround (`Rafostar/clapper#560`), update-safety hardening (`deviceinfo_flash_kernel_on_update="false"`, `/boot` sync, 20 `/etc/apk/world` pins), `uclamp` UI boost (`cappu-uclamp-ui`), 2 A USB-C charger guard (`cappu-charger-init`), UCM2 (`cappu.conf` / `HiFi.conf`), and `powervr-bigstack.c`
- Dual-mode Android/Linux TWRP integration (`android_twrp_xiaomi_cappu`)
