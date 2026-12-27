# Nura Linux `v1.0-beta6` — Xiaomi Mi Pad 3 (`cappu`)

Clean, data-free TWRP-flashable ROM release for the **Xiaomi Mi Pad 3 (`cappu`, MediaTek MT8176, PowerVR GX6250)** based on mainline Linux `v7.4-rc7` (`#59`) and Mesa `26.3.2` (`.55b` ICD / `.55a` Gallium+Zink).

> **Recommended recovery:** dual-mode [`twrp-3.7.0_11-0-cappu-r5`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r5) (minimum `r4` for `zstd` + `sgdisk`).
> **Install via** `adb sideload`, USB-OTG, or `/tmp` (`adb push <zip> /tmp/`). **Do NOT install from Internal Storage** (`/linux_root` / `/sdcard`).
> **Default user:** `user` / PIN `123456` (change immediately with `passwd`).

---

## Changes since `v1.0-beta5`

### Kernel `#59` (`2efe718f3`, `patches/0067`–`0076`)
- **`usb: mtu3` (`0067`):** reports `USB_STATE_NOTATTACHED` when the gadget stops.
- **`drm/imagination` (`0068`–`0075`):**
  - Reports per-client GPU memory usage via DRM `fdinfo` (`drm_show_memory_stats()`).
  - Hardens lost-device handling and teardown: skips jobs on lost devices, silences teardown warnings on lost devices, avoids dropping a PM reference not taken by `pvr_power_reset()`, unplugs lost devices from a work item (`xchg`), re-arms the watchdog on failed suspend, and powers down the GPU in `pvr_remove()` even when pinned.
  - Sets `default_dusts_num_init = max(1U, num_clusters / 2)` (`0072`).
- **`clocksource/drivers/timer-mediatek` (`0076`):** stops the timer before enabling its IRQ.
- **MT8176 OPP verification:** both `1703 MHz` (A53, `armca7pll=1703000000`, `+12.96 %`) and `2106 MHz` (A72, `armca15pll=2106000000`, `+16.59 %`) were empirically confirmed to scale on real MT8176 hardware and are kept intact.
- **Modules & `/boot` sync:** `modules-update-59.tar.gz` ships the matching `#59` `powervr.ko.zst` (required because `CONFIG_DRM_POWERVR=m`), and `/boot` (`/boot.img`, `/vmlinuz`, `/mt8176-xiaomi-cappu.dtb`, `/dtbs/mediatek/mt8176-xiaomi-cappu.dtb`, `/config-7.4.0-rc7`) is synchronized to `#59`.

### Mesa `26.3.2` (`.55b` ICD / `.55a` LLVM-free Gallium+Zink, `mesa-patches/ryanabx-26.3/`)
- Integrated **20 PowerVR/PCO/Zink patches** from `ryanabx/pmaports` (`0004`, `0007`, `0009`–`0011`, `0015`, `0018`–`0021`, `0023`, `0025`–`0027`, `0029`, `0030`, `0032`, `0034`, `0039`, `0062`), with `0015`, `0019`, `0023`, `0025`, `0030`, `0034`, and `0039` rebased cleanly onto Mesa `26.3.2` + `cappu-26.3`.
- **Controlled same-session A/B benchmark** (unlocked `phoc` `WLR_RENDERER=gles2`, `DSI-1 dpms=On`, `ScreenSaver.GetActive=false`, `clapper 1080p30`, constant `.55a` Gallium + `libgstvideo4linux2.so.56`, `5 s` steady state after `2 s` warmup, `0` `dmesg` errors / `0` GPU faults):

| ICD | Video | `gpu`/s | `vcodec`/s | `vpu`/s | `ovl`/s | CPU idle | `Shmem` | `clapper` `fdinfo` (tot/shr) |
| :--- | :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `.54` | VP9 | `115.5` | `10.8` | `35.0` | `60.1` | `92.7 %` | `325.1 MB` | `96.8 / 49.3 MiB` |
| `.55a` | VP9 | `84.7` | `10.6` | `34.2` | `60.0` | `92.7 %` | `286.5 MB` | `96.9 / 49.3 MiB` |
| **`.55b`** | **VP9** | **`87.3`** | **`10.6`** | **`34.1`** | **`60.0`** | **`93.0 %`** | **`278.0 MB`** | **`88.7 / 49.3 MiB`** |
| `.54` | H.264 | `204.3` | `22.6` | `69.7` | `60.1` | `87.4 %` | `286.0 MB` | `96.8 / 49.3 MiB` |
| `.55a` | H.264 | `151.3` | `22.3` | `68.8` | `60.0` | `87.9 %` | `286.6 MB` | `96.8 / 49.3 MiB` |
| **`.55b`** | **H.264** | **`153.2`** | **`22.4`** | **`69.2`** | **`60.0`** | **`88.4 %`** | **`278.1 MB`** | **`88.8 / 49.3 MiB`** |

- **Result (`.55b` selected):** reduces `gpu` IRQs/s by **`24.4 %` (VP9)** / **`25.0 %` (H.264)** vs. `.54`, achieves the highest CPU idle on both codecs, and cuts `Shmem` by **`8.5 MB`** (`clapper` `fdinfo` **`−8.0 to −8.2 MiB`**) vs. `.55a` via linear window-sized images (`0019`+`0023`).
- `glmark2-es2-wayland` (same `phoc` session): **`203` (`.54`) → `211` (`.55a`) → `212` (`.55b`, `+4.4 %`)**; `showtime` warm start median: `1993.4 → 1947.7 ms`.

### GStreamer (`gst-patches/0005`, `libgstvideo4linux2.so.56`)
- Preserves YUV colorimetry and chroma-site metadata in `v4l2transform` (ported from `ryanabx/pmaports` `gst-plugins-good/0008`). Verified live with `clapper` H.264/VP9 (`0` crashes, `0` IOMMU/GPU faults).

### Userspace
- Masked 3 unused Evolution user services (`evolution-source-registry.service`, `evolution-addressbook-factory.service`, `evolution-calendar-factory.service` → `/dev/null`).
- Retains all `v1.0-beta5` update-safety measures (`20` `/etc/apk/world` pins incl. `spirv-tools=1.4.357.0-r0`, `deviceinfo_flash_kernel_on_update="false"`, `CLAPPER_SINK_IMPORTER_PATH` workaround, `lz4` `zram` `50 %`).

---

## Included from `v1.0-beta5` (Highlights)
- **Kernel `#54`–`#58`:** `CONFIG_BLK_WBT=y`/`CONFIG_BLK_WBT_MQ=y`, `drm/mediatek` alpha/blending/`min_width=1` (`0059`–`0061`), `mtk-vcodec-dec` compose rect & `powervr` CCCB fence (`0062`–`0063`), `brcmfmac` `arpoe=0` cold-ARP fix (`0064`), `CONFIG_BT_LE=y` & `SW_LID` `150 ms` debounce (`0065`), `cpu-thermal` `200 ms` polling & `2048:2048` cooling weights (`0066`).
- **Media, Camera & Tuning:** `CLAPPER_SINK_IMPORTER_PATH` (`Rafostar/clapper#560`), `nvdata` factory Wi-Fi/BT MACs (`/dev/rfkill`-safe `cappu-btaddr`), `libcamera v0.8.0` dual camera (`s5k3l8.yaml`, `s5k5e8.yaml`, contrast AF, 14-bit `DebayerEGL`), `clampazzo` `CPUWeight=100` drop-in masks, `sysctl`/debloat tuning.
