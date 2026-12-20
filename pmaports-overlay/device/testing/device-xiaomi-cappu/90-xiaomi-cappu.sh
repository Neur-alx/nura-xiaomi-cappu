export LD_PRELOAD=/usr/lib/libpowervr-bigstack.so
export PVR_I_WANT_A_BROKEN_VULKAN_DRIVER=1
export MESA_LOADER_DRIVER_OVERRIDE=zink
export WLR_RENDERER=vulkan
export WLR_RENDER_DRM_DEVICE=/dev/dri/renderD128
export GSK_RENDERER=cairo
export MOZ_ENABLE_WAYLAND=1
