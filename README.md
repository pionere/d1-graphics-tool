# Diablo 1 Graphics Tool
[![GitHub release (latest by date including pre-releases)](https://img.shields.io/github/v/release/pionere/d1-graphics-tool?include_prereleases)](https://github.com/pionere/d1-graphics-tool/releases)
<!--
![GitHub release (latest by date including pre-releases)](https://img.shields.io/github/v/release/pionere/d1-graphics-tool?include_prereleases)
![GitHub release (latest by date including pre-releases)](https://img.shields.io/github/downloads-pre/pionere/d1-graphics-tool/latest/total)
[![Windows-x64](https://github.com/pionere/d1-graphics-tool/actions/workflows/windows.yml/badge.svg)](https://github.com/pionere/d1-graphics-tool/actions/workflows/windows.yml)
[![Windows-x86](https://github.com/pionere/d1-graphics-tool/actions/workflows/windows-32.yml/badge.svg)](https://github.com/pionere/d1-graphics-tool/actions/workflows/windows-32.yml)
[![Linux](https://github.com/pionere/d1-graphics-tool/actions/workflows/linux.yml/badge.svg)](https://github.com/pionere/d1-graphics-tool/actions/workflows/linux.yml)
[![macOS](https://github.com/pionere/d1-graphics-tool/actions/workflows/macos.yml/badge.svg)](https://github.com/pionere/d1-graphics-tool/actions/workflows/macos.yml)
-->

Diablo 1 Graphics Tool can display and edit non-standard assets of Diablo 1 (CEL/CL2/SMK graphics files, DUN/RDUN dungeon files and PAL/TRN/TIL/MIN/SOL/AMP/TMI metadata).

![Screenshot 1](/resources/demo001.gif)

This tool is cross-platform, it can be compiled on Windows, Linux, or macOS (using the Qt5/6 Framework).  
Go to the [releases page](https://github.com/pionere/d1-graphics-tool/releases) to download the latest build.

## Features
- Regular, level and compiled CEL support with animation.
- Mono and multi-group CL2 support with animation.
- (R)DUN support with option to generate in-game dungeons.
- SMK support with animation and sound.
- PAL/TRN/TRS support.
- Support to upscale assets (graphics/tilesets).
- Editing tables of c/cpp files.
- Adding graphics from image files (PNG, BMP, JPG, WEBP, etc...) or PCX.
- Exporting to (multiple) image files (PNG, BMP, JPG, WEBP, etc...).
- Importing font files (ttf or otf).
- Command line conversion between sprites/tilesets and images.

## Command line

`D1GraphicsTool convert [options] <input>... <output>` converts without opening the GUI, run `D1GraphicsTool convert --help` for all options.

```sh
# folder of frames (natural order) to a CL2 with 8 directions
D1GraphicsTool convert -p town.pal frames/ monster.cl2 --groups 8
# sprite to a folder of PNGs, a sheet (one row per group) or an animated GIF
D1GraphicsTool convert -p town.pal monster.cl2 frames/
D1GraphicsTool convert -p town.pal monster.cl2 sheet.png
# tileset to a sheet of flat tiles and back, keeping the subtile numbering of the original TIL
D1GraphicsTool convert -p town.pal town.cel tiles.png
D1GraphicsTool convert -p town.pal tiles.png new/town.cel --til town.til
# sheet of flat tiles to a new tileset with deduplicated frames and subtiles
D1GraphicsTool convert -p town.pal tiles.png new/town.cel --tiles 128
```

For a full list of features and changes see our [changelog](CHANGELOG.md).

## Acknowledgements
I would like to thank anyone who contributed to the development, bug reporting or testing of this tool.

# Legal

Diablo 1 Graphics Tool is made publicly available and released under the Sustainable Use License (see [LICENSE](LICENSE.md))
