# Special build: only these plugins are built and shipped. Open ones come from iwp/plugins,
# closed ones from plugins/ of this repository; the names are looked up in both.
set(IWP_PLUGINS
    transport/tcp
    transport/serial
    transport/sim          # software instrument: lets the example run without hardware
    device/console
    device/hello           # closed (this repository)
)
