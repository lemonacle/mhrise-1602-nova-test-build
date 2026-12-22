# Monster Hunter Rise 4:3 for Peanuts Native

A test mod for the global Switch release of Monster Hunter Rise **16.0.2** in
**Peanuts Native 0.2.2.1**, tested on the Retroid Pocket Nova. The mod requests
1280 × 960 handheld or 1440 × 1080 docked and adapts the detailed-map layers,
loading screens, dialog and quest backdrops, monster intro overlays, and parts
of the gameplay HUD. It also repositions the weapon gauges when swapping
weapons.

[Download the r2 mod ZIP](https://github.com/lemonacle/mhrise-1602-nova-test-build/releases/download/r2/MHRise-16.0.2-Peanuts-Nova-4x3-Layout-Test-r2.zip)

## Install

1. In Peanuts Native, open **Monster Hunter Rise → Mods & Cheats → Mods → Add**.
2. Select the ZIP. Enable it and disable older versions of this mod and other
   Rise resolution patches.
3. Choose **Build with mods**. On the Nova, use **Display → Fit**.

Peanuts Native builds a separate modded game from your own files. The ZIP
contains a version-specific window patch and the mod's own guest module. The
repository and releases contain only the mod, its build source, and its
documentation.

The Switch title ID is `0100B04011742000` and the main build ID is
`C9A3DD7702075ECD90101F45553895822804D38F`.

## Known issues from Nova testing

- Some menus appear stretched, and some HUD elements may still be stretched.
- Gaps in some overlays can expose gameplay underneath.
- A model can briefly appear black on its first appearance while textures
  load. This was observed with a monster on first encounter.

These observations came from testing Rise in Peanuts Native with the mod
enabled. The cause of each issue still needs to be isolated against the
unmodded Peanuts build.

## Build the mod

Use Python 3 and [devkitPro](https://devkitpro.org/wiki/Getting_Started) with
devkitA64 and Switch tools installed. Set `DEVKITPRO` to the devkitPro
installation directory or pass it explicitly. Building the mod does not
require a copy of the game.

```sh
python3 build.py
python3 build.py --devkitpro /path/to/devkitpro
```

The importable ZIP is written to `dist/`.

## Credits and references

- **yun-wulian** identified the game-window sizing instructions and wrote
  `adaptive_gui.lua`, the reference for the backdrop and resolution-adjustment
  rules. [yun-wulian/mhrise-recomp](https://github.com/yun-wulian/mhrise-recomp)
- **klark231 and the mhrise-recomp contributors** supplied the Android port
  and the upstream backdrop implementation used as the starting point for
  the Nova layout work. [mhrise-recomp](https://github.com/klark231/mhrise-recomp) · [Upstream backdrop changes](https://github.com/klark231/mhrise-recomp/commit/d20b4e5bf6204e1e3b8f346e4815fb01c388d974)
- **igawa6, davdxpx, and the Peanuts Native contributors** supplied the
  Android runtime, ExeFS mod format, and guest hook support used for this
  port. [Peanuts Native](https://github.com/igawa6/peanuts-native) · [Guest hook support](https://github.com/igawa6/peanuts-native/pull/1101)
- **shadowninja108 and the exlaunch contributors** provided a reference for
  the Switch guest-module hooks supported by Peanuts Native. [exlaunch](https://github.com/shadowninja108/exlaunch)
- **Praydog and the REFramework contributors** provided the managed type
  database and reflection references used by the original Android layout
  work. [REFramework](https://github.com/praydog/REFramework)

The mod source is licensed under [GPL-3.0](LICENSE).
