# Nura Linux `v1.0-beta5` — Xiaomi Mi Pad 3 (`cappu`)

Clean, data-free TWRP-flashable ROM release for the **Xiaomi Mi Pad 3 (`cappu`, MediaTek MT8176, PowerVR GX6250)** based on mainline Linux `v7.4-rc7` (`#58`) and Mesa `26.3.2` (`.54`).

> **Recommended recovery:** dual-mode [`twrp-3.7.0_11-0-cappu-r5`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r5) (minimum `r4` for `zstd` + `sgdisk`).
> **Install via** `adb sideload`, USB-OTG, or `/tmp` (`adb push <zip> /tmp/`). **Do NOT install from Internal Storage** (`/linux_root` / `/sdcard`).
> **Default user:** `user` / PIN `123456` (change immediately with `passwd`).

---

## Changes since `v1.0-beta4`

### Kernel `#58` Thermal Tuning (`0fdc9a973`, `patches/0066`)
- **`cpu-thermal` (`mt8176-xiaomi-cappu.dts`):** reduced `polling-delay-passive` from `1000 ms` to **`200 ms`** and balanced cooling-map weights (`map0` 4× A53 / `map1` 2× A72) from `1024:3072` to **`2048:2048`**.
- **Measured improvement:** damps `power_allocator` bang-bang oscillation from `±16 °C` (`70.3–87.5 °C`, A53 pinned down to `507 MHz` before A72 scales) down to a **`3.7 °C`** spread (`81.7–85.4 °C`, A53 `1105–1703 MHz` / `cdev0 <= 4`, A72 `1404–2106 MHz` / `cdev1 <= 3`).
- **Kernel image size:** uncompressed `Image` `21,897,224` B (`20.88 MiB < 28 MiB` LK limit); `boot.img` `10,487,808` B.

### Clapper / Pipeline Hardware Video Fix (`Rafostar/clapper#560`)
- **Problem:** `clapper 0.10.0-r2` on Alpine `edge` ships `libgstclappergluploader.so`, which crashes on `DMA_DRM` buffers (`GLColorConvert caps: EMPTY` → `gstglcolorconvert.c:1409`).
- **Update-safe workaround (no package pin needed):** exports `CLAPPER_SINK_IMPORTER_PATH=/usr/lib/xiaomi-cappu/clapper-importers` (`90-xiaomi-cappu.conf`, `90-xiaomi-cappu.sh`, `greetd-zz-xiaomi-cappu.conf`), containing only a symlink to `/usr/lib/clapper-0.0/gst/plugin/importers/libgstclapperglimporter.so` so `apk upgrade` updates the underlying library transparently.
- **Verified (`DirectDmabuf`, `1080p30`, `0` crashes, `0` `dmesg` errors):**
  - **VP9 (`v4l2vp9dec0`):** **`93.5 %` CPU idle**, `33–39` GPU IRQs/s, `30.4` vcodec IRQs/s, `393 MB` `Shmem`.
  - **H.264 (`v4l2h264dec0`):** **`88.3 %` CPU idle**, `30.0` vcodec IRQs/s, `393 MB` `Shmem`.

### Update Safety & `/boot` Synchronization
- **Expanded `/etc/apk/world` pins (`13` → `20`):** protects patched packages, subpackages, local device/kernel packages, and unversioned `libSPIRV-Tools.so` ABI for pinned Mesa `26.3.2`:
  - `device-xiaomi-cappu=1-r0`, `firmware-xiaomi-cappu=1-r0`, `linux-xiaomi-cappu=7.4.0_rc7-r0`
  - `gst-plugins-good=1.28.9-r1`, `gst-plugins-good-lang=1.28.9-r1`
  - `libcamera=99990.8.0-r1`, `libcamera-gstreamer=99990.8.0-r1`, `libcamera-ipa=99990.8.0-r1`, `libcamera-tools=99990.8.0-r1`
  - `mesa=26.3.2-r0`, `mesa-dri-gallium=26.3.2-r0`, `mesa-egl=26.3.2-r0`, `mesa-gbm=26.3.2-r0`, `mesa-gl=26.3.2-r0`, `mesa-gles=26.3.2-r0`, `mesa-vulkan-imagination=26.3.2-r0`
  - `phoc=0.59.0-r0`, `phoc-lang=0.59.0-r0`, `phoc-schemas=0.59.0-r0`
  - `spirv-tools=1.4.357.0-r0`
- **`/boot` completely synchronized to `#58`:** `/boot/boot.img`, `/boot/vmlinuz`, `/boot/mt8176-xiaomi-cappu.dtb`, **`/boot/dtbs/mediatek/mt8176-xiaomi-cappu.dtb`**, and **`/boot/config-7.4.0-rc7`** all match Kernel `#58` (preventing stale-DTB drift during `boot-deploy` triggers).
- **Explicit safety guard:** `deviceinfo_flash_kernel_on_update="false"` is explicitly set in `/usr/share/deviceinfo/device-xiaomi-cappu`.
- Verified live with `apk upgrade --simulate` and `apk upgrade --simulate -a` (`rc=0`, `0` solver conflicts).

---

## Included from `v1.0-beta4` (Highlights)
- **Kernel `#54`–`#57`:** `CONFIG_BLK_WBT=y`/`CONFIG_BLK_WBT_MQ=y`, `drm/mediatek` alpha/blending/`min_width=1` (`0059`–`0061`), `mtk-vcodec-dec` compose rect & `powervr` CCCB fence (`0062`–`0063`), `brcmfmac` `arpoe=0` cold-ARP fix (`0064`), `CONFIG_BT_LE=y` & `SW_LID` `150 ms` debounce (`0065`).
- **Graphics & Video:** Mesa `26.3.2` `.54` PowerVR ICD + `.53` LLVM-free Gallium/Zink (`WLR_RENDERER=gles2`), `phoc-opaque` (`glmark2` score `285`), `libgstvideo4linux2.so.55` zero-copy `MT21C` decode & H.264/VP8 HW encode, live Epiphany YouTube `1080p` (`85.9 %` CPU idle, `321.2` GPU IRQs/s, `Shmem 1305 MB`).
- **Connectivity, Camera & Tuning:** `nvdata` factory Wi-Fi/BT MACs (`/dev/rfkill`-safe `cappu-btaddr`), `libcamera v0.8.0` dual camera (`s5k3l8.yaml`, `s5k5e8.yaml`, contrast AF, 14-bit `DebayerEGL`), `clampazzo` `CPUWeight=100` drop-in masks (`eff_uclamp=666/1024`), `lz4` `zram` (`50 %`), `sysctl`/debloat tuning.

## Known Limits
- `apk add pipeline` is currently blocked by an Alpine `edge` Python `3.14→3.15` package rebuild skew; once resolved, `pipeline` inherits the `CLAPPER_SINK_IMPORTER_PATH` fix automatically.
- SoftISP `DebayerEGL` (`libcamera-patches/0003`) is supported; `mode: cpu` remains the default because it is faster at full rear resolution.
- VPU firmware `1.2.0` has a VP8 decode limit above `1024 px` width when a segment map is reused across frames.
- **Speaker safety:** `tfa989x` runs in DSP-bypass without stock speaker protection (`DAC1 <= 143` / `−12 dB`, UCM default `135` / `−15 dB`, `STO2 ADC Boost Gain Volume = 0`).
- **Browser video / `Shmem`:** YouTube auto-negotiates `1080p60` (`60000/1001`) on high-frame-rate videos in Epiphany (`~1000` GPU IRQs/s, `~1.8–1.9 GiB` `Shmem`); switching to `30 fps` lowers load.
- **Bluetooth OBEX:** `obex.service` is active on the user D-Bus (`org.bluez.obex`); `00001105` (OBEX Object Push) UUID visibility after reboot remains to be re-verified.
