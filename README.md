# Clock Overlay

Clock overlay written with [GTK4 Layer Shell](https://github.com/wmww/gtk4-layer-shell).

Meant to fit specifically for my purposes, probably a good starting ground for someone working on a overlay like this as well.

![Example screenshot for how the clock looks at runtime](./assets/screenshot.webp)

## Building

```bash
meson setup build
meson compile -C build
./build/clock-overlay # then have fun!
```
