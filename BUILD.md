# Render a shot

Use an Apple Silicon Mac with a local Metal device and the Xcode Command Line Tools. Run `xcode-select --install` if you need the compiler. Still images use only macOS frameworks. The build makes no network requests.

```sh
./render
open out/coliseum.png
```

This renders frame 74 at 1280 × 720. Look for the wheel on the brass rail and the rising sections of red seats. The first run builds `out/projector`. Changes to the Objective-C++ code, headers or camera data trigger a rebuild. Metal reads the shader at each launch.

## Change the timing

```sh
./render --frame 74 --advance 6 --output out/early.png
open out/coliseum.png out/early.png
```

The camera stays at frame 74. The physical action advances a quarter second along the model clock. Try `--advance -6` to delay it. This control works on frames 0–95 and accepts shifts up to 12 frames either way.

## Render motion

Install FFmpeg with the libx264 encoder for MP4 output. For example, with Homebrew run `brew install ffmpeg`.

```sh
./render --movie 51 96 --width 960 --samples 4 --output out/seats.mp4
open out/seats.mp4
```

Frame 51 starts the shot and frame 96 starts the next one. That gives 45 frames at 24 fps. Use `--movie 0 96` for both opening shots or `--movie 0 2655` for the whole silent sequence. Start with `--width 640 --samples 1` for a quick preview. Each additional sample rebuilds the model at a different instant within the shutter interval.

Use `./render --help` for limits and defaults. Each successful run replaces its output file. Set `--output` to keep versions. Run `./tests/smoke` to check invalid ranges, PNG dimensions and the timing change. With FFmpeg and ffprobe installed the test also renders, counts and decodes the 45-frame clip.

## Find the moving parts

Start in [film.mm](src/film.mm). The models share one translation unit. The renderer rebuilds vertices and triangles for each sample, renders light and depth passes, then resolves the image in [optics.metal](src/optics.metal).

| Frame to try | What to edit |
| --- | --- |
| 0, 74 | The crest, seats and lifting gallery in [emblems.h](src/emblems.h) |
| 380 | The station and cable cars in [metropolis.h](src/metropolis.h) and [civic.h](src/civic.h) |
| 624 | Folded sheet metal in [concert.h](src/concert.h) |
| 954, 1030 | Mosaic and towers in [pueblo.h](src/pueblo.h) |
| 1251, 1520 | Bridge, crane and cargo in [harbor.h](src/harbor.h) |
| 2004 | Wheel and pier in [coast.h](src/coast.h) and [park.h](src/park.h) |
| 2581 | The title die in [lettering.h](src/lettering.h) |

[Ribbon](src/ribbon.h) maps the final edit to the shutter clock. [Crossings](src/crossings.h) maps that clock to source frames. The camera samples in [camera.inc](src/camera.inc) run at 24 fps in world space. [Stability](src/stability.h) interpolates between them within shot boundaries.

## What changes in this edition

The production camera path, animation code and shading run locally. The repository omits the survey rasters, building and road files, fonts, reference images and audio. [Relief](src/relief.h) and [neighborhood](src/neighborhood.h) generate a simplified landscape, street grid and residential lots. The relief inscription and title share hand-drawn stroke paths. Expect the largest differences on wide flights, especially around downtown, the harbor and the bluffs. The export uses 8-bit PNG or H.264 for previews.

The MIT license covers the original software and documentation. It grants no rights to the finished film, soundtrack, promotional media, third-party data, architectural designs or trademarks. The model uses selected geographical measurements and route references from the U.S. Census Bureau’s [TIGER/Line](https://www.census.gov/geographies/mapping-files/time-series/geo/tiger-line-file.html), USGS [3DEP](https://www.usgs.gov/3d-elevation-program) and Los Angeles County’s [LARIAC](https://lariac-lacounty.hub.arcgis.com/). The mechanisms and compressed geography are artistic interpretations.
