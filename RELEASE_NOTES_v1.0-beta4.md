# Nura Linux `v1.0-beta4` — Xiaomi Mi Pad 3 (`cappu`)

Clean, data-free TWRP-flashable ROM release for the **Xiaomi Mi Pad 3 (`cappu`, MediaTek MT8176, PowerVR GX6250)** based on mainline Linux `v7.4-rc7` (`#57`) and Mesa `26.3.2` (`.54`).

> **Recommended recovery:** dual-mode [`twrp-3.7.0_11-0-cappu-r5`](https://github.com/Neur-alx/android_twrp_xiaomi_cappu/releases/tag/twrp-3.7.0_11-0-cappu-r5) (minimum `r4` for `zstd` + `sgdisk`).
> **Install via** `adb sideload`, USB-OTG, or `/tmp` (`adb push <zip> /tmp/`). **Do NOT install from Internal Storage** (`/linux_root` / `/sdcard`).
> **Default user:** `user` / PIN `123456` (change immediately with `passwd`).

---

## Highlights & Changes since `v1.0-beta3`

### Kernel `#54`–`#57` (`v7.4-rc7`, `85f058172`)
- **Storage writeback throttling (`#54`):** enabled `CONFIG_BLK_WBT=y` and `CONFIG_BLK_WBT_MQ=y` (`wbt_lat_usec=2000` on `mmcblk0`).
- **`drm/mediatek` fixes (`#54`, `patches/0059`–`0061`):** top-byte plane alpha, premultiplied blending on MT8173/MT8176, and lowered minimum framebuffer size (`min_width = 1`).
- **`vcodec` & `powervr` fixes (`#55`, `patches/0062`–`0063`):** report visible rectangle as default compose rect in `mtk-vcodec-dec` and take CCCB fence reference under lock in `drm/imagination`.
- **`brcmfmac` cold-ARP fix (`#56`, `patches/0064`):** added `arpoe` module parameter (default `1`) and shipped `/etc/modprobe.d/90-xiaomi-cappu-brcmfmac.conf` (`options brcmfmac arpoe=0`). Verified after 25 s idle (`STALE`): `ping -c 4` **4/4, 0% packet loss** (`7.697/19.433/52.117 ms`).
- **Bluetooth LE & Lid switch (`#57`, `patches/0065`):** enabled `CONFIG_BT_LE=y`, added `debounce-interval = <150>;` (150 ms) to `SW_LID` (`switch-lid`) in the Device Tree, shipped `/etc/systemd/logind.conf.d/90-xiaomi-cappu-lid.conf` (`HandleLidSwitch=suspend`, `HandleLidSwitchExternalPower=suspend`), and enabled `obex.service` for Bluetooth file transfers.
- **Kernel image size:** uncompressed `Image` `21,897,224` B (`20.88 MiB < 28 MiB` LK limit).

### Wi-Fi & Bluetooth Factory MACs
- **`90-xiaomi-cappu-wifi.conf`:** disables Wi-Fi powersave (`wifi.powersave = 2`) and MAC randomization (`cloned-mac-address = permanent`, `scan-rand-mac-address = no`) in `/usr/lib/NetworkManager/conf.d/`.
- **`cappu-factory-mac` & `cappu-factory-mac.service`:** reads factory Wi-Fi and Bluetooth MAC addresses read-only (`ro,noload`, immediately unmounted) from `nvdata`.
- **`cappu-btaddr` (`/dev/rfkill`-safe) & `obex.service`:** programs the factory Bluetooth address via Broadcom `0xFC01` using `/dev/rfkill` (`RFKILL_OP_CHANGE`) to work cleanly with `ProtectKernelTunables=true` in `bluetooth.service`. `obex.service` is enabled and active on the user D-Bus (`org.bluez.obex`; note `00001105` Object Push UUID visibility after the `#57` reboot is still under check).

### Performance, `uclamp`, `zram`, and Debloat Tuning
- **Fixed `uclamp.min = 666` (`65 %`) inheritance across Phosh & apps:** masked `/usr/lib/systemd/user/{service,scope}.d/clampazzo.conf` (their `CPUWeight=100` forced `systemd` to enable the `cpu` controller under `session.slice`/`app.slice`, resetting `effective uclamp.min` to `0` on `phosh`, `phosh-osk-stevia`, and `epiphany`). Verified live: `phoc`, `phosh`, `phosh-osk-stevia`, `epiphany`, and `WebKitWebProcess` all keep `effective uclamp.min >= 666` (staying on the A72 cluster).
- **`zram` & `sysctl` tuning:** switched `deviceinfo` to `lz4` at `50 %` RAM (`1938 MB` instead of `5.8 GiB` `zstd`), added `/etc/sysctl.d/90-xiaomi-cappu.conf` (`vm.swappiness=100`, `vm.page-cluster=0`, `-kernel.hung_task_panic=0`, `-kernel.hung_task_timeout_secs=120`, `-kernel.softlockup_panic=0`, `kernel.panic_on_oops=0`), and added a `postmarketos-zram-swap.service` drop-in overriding `zramstart`'s hardcoded `vm.swappiness=180`.
- **Boot console & unused services:** enabled `ShowStatus=error` (`/etc/systemd/system.conf.d/90-xiaomi-cappu.conf`), masked unused daemons (`ModemManager`, `tuned`, `tuned-ppd`, `cups.{service,socket,path}`, `fbd-alert-slider`, and `org.gnome.SettingsDaemon.{Smartcard,Wwan,PrintNotifications,UsbProtection}`), and disabled unused XDG autostart entries (`Evolution-alarm-notify`, `localsearch-3`, `geoclue-demo-agent`) via `Hidden=true`.

### GPU & Compositor (`Mesa 26.3.2` `.54` + `phoc-opaque`)
- **Mesa PowerVR GX6250 `.54`:** synced `cappu-26.3` patches `0001`–`0027` (excluding Android-only `0003`; `0024` is already carried as `mesa-patches/0008`). In `v1.0-beta4`, `libvulkan_powervr_mesa.so` is `.54`, while LLVM-free `19 MB` `libgallium-26.3.2.so` / Zink libs remain `.53`; default `WLR_RENDERER=gles2`.
- **`phoc-opaque` (`5adfaa848b8e`):** added `phoc-patches/0001-render-draw-opaque-surfaces-without-blending.patch` for `phoc-0.59.0` (by Todd Chamberlain).
- **`glmark2-es2-wayland` (`800×600`, `-b build -b texture`, `WLR_RENDERER=gles2`):**
  - **`#55` / Mesa `.54`:** Score **`285`** (`build` `317 FPS` / `texture` `256 FPS`), `0` GPU faults.
  - **`#54` / Mesa `.53`:** Score **`199`** (`build` `211 FPS` / `texture` `189 FPS`).
  - **`#53` / Mesa `.52` baseline:** Score **`105`** (`build` `131 FPS` / `texture` `82 FPS`).

### Dual Camera & SoftISP (`libcamera v0.8.0`)
- **Tuning files:** `s5k3l8.yaml` (rear 13 MP) and `s5k5e8.yaml` (front 5 MP).
- **Contrast AF (`libcamera-patches/0002`):** `sensor_->focusLens()` helper binding `DW9763` (`dw9714`) with frame-settled probe/hill-climb/fine/locked tuning (`AfState = 2` at `focus_absolute = 382`, `LensPosition = 3.734115` on live rear `2048×1536`).
- **14-bit unpacked Bayer `DebayerEGL` (`libcamera-patches/0003`):** GPU debayering supported; `/etc/libcamera/configuration.yaml` stays on `mode: cpu` by default (`~7.5 fps` vs. `~5.0 fps` at `4208×3120`, `~15–30 fps` vs. `~10–30 fps` at `2048×1536`, `~29.9 fps` at front `1296×972`).

### Hardware Video Achievements & Benchmarks
- **Zero-copy `MT21C` DMABuf decode + `class_data` UAF fix (`gst-patches/0001`):** filled `bdata`/`class_data` before `gst_element_register` for the `MT21C` raw decoder (`libgstvideo4linux2.so.55`).
- **Raw V4L2 M2M (`720p30` H.264 → `MT21C` → `NM12` DMABuf):** **`122.1 fps`**, `0` IOMMU faults.
- **GStreamer `v4l2h264dec` (`1080p30` H.264 High@L4.1, DMABuf → `NV12`/`I420`):** **`47.4–47.8 fps`** (with `glimagesink`: **`45 %` CPU** vs. `174 %` software decode — **8× less user CPU**).
- **GStreamer `v4l2vp9dec` (`DMABuf → GLMemory`):** `240p`–`480p` (`854×480` cropped) and `1080p` (`1920×1080`) zero-copy (`0` faults).
- **GNOME Web (Epiphany, `#57` / Mesa `.54` / `WLR_RENDERER=gles2`, `webkit2gtk-6.0 2.54.4-r1`, `Dmabuf Passthrough` `DMA_DRM`/`YU12`, with `uclamp`/`zram`/debloat tuning):**
  - Live YouTube **`1080p`** (smooth playback, all UI/browser processes on A72): **`85.9 %` CPU idle** (`usr 6.4 %`, `sys 5.7 %`, `irq 1.6 %`, `sirq 0.3 %`, `iow 0.0 %`), `vcodec 65.6/s`, `vpu 191.8/s`, `ovl 60.0/s`, **`gpu 321.2/s`**, `Shmem 1305 MB` flat, `MemAvailable 983–1020 MB`, `SwapUsed 64 MB` (`lz4`), `WebKitWebProcess 43.0 %` / `phoc 11.8 %` / `epiphany 6.2 %`, `0` `dmesg` errors (`cpu-thermal 80.2 °C`).
  - Local `1080p30` H.264: **`~29.9 fps`** (after a one-time `t ≈ 2.35 s` loop reset), **`0` dropped**, `89.4 %` CPU idle, `119.0` GPU IRQs/s.
  - Local `1080p30` VP9: **`29.7 fps`**, **`0` dropped**, `84.9 %` CPU idle, `264.1` GPU IRQs/s (vs. software VP9: `18.5 fps`, `29` dropped, `63.1 %` idle, `622.6` GPU IRQs/s).
  - *(Before `clampazzo`/`zram`/debloat fix, live YouTube MSE `mlguGHEeVO0` at `1080p60` drew `gpu 1001.0/s`, `Shmem 1834–1931 MB`, `66.8 %` CPU idle; pre-`beta3` baseline on Mesa `.51` / `WLR_RENDERER=vulkan` / `ZINK_DEBUG=rp`: `1080p` `0` dropped / `79.9 %` CPU idle, `720p60` fullscreen `78.3 %` CPU idle.)*
- **Hardware Video Encoding (`mtk-vcodec-enc` + `gst-patches/0003`–`0004`):**
  - `v4l2h264enc`: `1280×720`, `1408×1056`, and `1920×1088` `High@L4.2` — **`60/60` frames** with IDR in frame 1.
  - `v4l2vp8enc`: `1280×720` — **`60/60` frames**.

---

## Known Limits
- SoftISP `DebayerEGL` (14-bit unpacked Bayer, `libcamera-patches/0003`) is supported, while `mode: cpu` remains the default in `/etc/libcamera/configuration.yaml` because it is faster at full rear resolution.
- VPU firmware `1.2.0` has a hardware/firmware limit for VP8 decoding above `1024 px` width when a segment map is reused across frames.
- **Speaker safety:** `tfa989x` runs in DSP-bypass without stock speaker protection; boost stays off, kernel caps `DAC1 Playback Volume` at `143` (`−12 dB`; UCM default `135` / `−15 dB`), and `STO2 ADC Boost Gain Volume` must stay `0`.
- **Browser video / `Shmem`:** YouTube auto-negotiates `1080p60` (`60000/1001`) on high-frame-rate videos in Epiphany (`~1000` GPU IRQs/s, `~1.8–1.9 GiB` `Shmem`); switching the player to `30 fps` lowers load.
- **Bluetooth OBEX:** `obex.service` is active on the user D-Bus (`org.bluez.obex`), but `00001105` (OBEX Object Push) was not listed in `bluetoothctl show` after the `#57` reboot.

## Package Pins (`/etc/apk/world`)
13 patched packages remain pinned against `apk upgrade` overwrites: `mesa`, `mesa-dri-gallium`, `mesa-egl`, `mesa-gbm`, `mesa-gl`, `mesa-gles`, `mesa-vulkan-imagination`, `gst-plugins-good`, `libcamera`, `libcamera-gstreamer`, `libcamera-ipa`, `libcamera-tools`, `phoc`.
