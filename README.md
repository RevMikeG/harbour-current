# Current

Native, privacy-first news for Sailfish OS. Alpha 1 prototype; not yet built or released. See docs/architecture.md.

## Development build (Alpha 1)

Use a Linux host with the Sailfish SDK and SailfishOS-5.1.0.11-aarch64 target installed. The ordinary build excludes experimental E5 dependencies.

```bash
sudo apt install python3-cairosvg python3-pil g++
python3 scripts/render-icons.py
python3 scripts/check-pulley-menus.py
sfdk config target=SailfishOS-5.1.0.11-aarch64
sfdk build
find RPMS -name 'harbour-current-*.rpm'
```

Run `sfdk check -s harbour PATH_TO_RPM` and `sfdk check -s rpmlint PATH_TO_RPM` before installing. This is an unverified development recipe. Launcher artwork uses the single rounded top-right Sailfish base shape. Raster icons are generated at 86, 108, 128 and 172 pixels. Every pulley menu must contain at most four actions. About remains under Settings.
