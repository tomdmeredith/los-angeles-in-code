# Los Angeles in Code

![The Pacific Wheel at sunset, rendered by the code in this repository](media/wheel.jpg)

A miniature Los Angeles builds itself in 110 seconds. The seats fan out at the Coliseum, a cable pulls two cars past each other on Angels Flight, and a streetlight in Pacific Palisades carries us into the title.

This is a working edition of the film’s renderer. Pick any of the **2,655 frames** and draw it on an Apple silicon Mac. The models, motion, camera paths and shaders are here. The streets, terrain and type have simpler replacements so you can run it without the production files.

## Move one thing

![A brass wheel trips the rising banks of seats, shown in a loop](media/seats.webp)

The tricky part of the second shot is getting you to see what starts it. The little wheel has to reach the first seats while you can still see both.

Install the Xcode Command Line Tools with `xcode-select --install` if needed. From the project folder, run this in Terminal.

```sh
./render
open out/coliseum.png
```

Now leave the camera where it was and start the action six frames earlier.

```sh
./render --frame 74 --advance 6 --output out/early.png
open out/coliseum.png out/early.png
```

![Frame 63 at the original timing and with the action advanced six frames](media/frame-63.jpg)

*Half a second into the shot, frame 63. On the left you can see the wheel. On the right more seats are up, but the wheel is already leaving the frame.*

To play both versions, install FFmpeg with libx264. With Homebrew, use `brew install ffmpeg`.

```sh
./render --movie 51 96 --width 960 --samples 4 --output out/seats.mp4
./render --movie 51 96 --width 960 --samples 4 --advance 6 --output out/early.mp4
open out/seats.mp4 out/early.mp4
```

The camera has **45 frames** to tell that story. Try three frames instead of six. The [trip mechanism](src/emblems.h) takes its timing from a wheel moving along the rail. Look for `seatTrip` and `bankPeriod`.

## Take the city apart

[![Curved metal at Walt Disney Concert Hall](media/concert-hall.jpg)](src/concert.h)

**Frame 624 · Walt Disney Concert Hall**
When a sheet bends, its surface should bend with it. The [panels](src/concert.h) carry coordinates measured along each sheet. The [shader](src/optics.metal) uses those coordinates so the finish stays put as the reflection travels.

[![Wire and mosaic hearts at Watts Towers](media/watts.jpg)](src/ribbon.h)

**Frame 1030 · Watts Towers**
Watch the hearts close between the [towers](src/pueblo.h). The [camera](src/ribbon.h) widens as the wire rises. The two scales of the model share a sightline so the camera can leave the lot.

[![Articulating crane arms at the Port of Los Angeles](media/crane.jpg)](src/harbor.h)

**Port of Los Angeles · Santa Monica**
The bridge cable leads into a [folding crane](src/harbor.h). The container has to meet the truck on a particular beat. To buy another second for the Ferris wheel without moving that beat, the [departure](src/pacificPass.h) gains time over the empty aisle and water, then gives it back as the spokes open.

**Play the opening cue**
With Python 3, run `python3 cue.py` and open `out/opening.wav`. This [short study](cue.py) uses the opening pitches and timing from *Canyons*, played with simple synthesized sounds. Move the downbeat from 1.50 to 1.75 seconds and watch what happens to the frame number. The film score used recorded instrument samples.

See [Build and shot guide](BUILD.md) for the timeline, renderer, setup, tests and differences from the finished film. The movie command outputs silent previews.

## Credits and use

Directed by **Tom Meredith**. Created in Codex with GPT-6.3 Astra using C++, Objective-C++, Metal and Python. [Sai Yeniganti’s Hyderabad film](https://x.com/saiyeniganti/status/2132312326116385243) inspired the project. The *Game of Thrones* opening titles were a creative reference. This is an independent project.

The original software, including the cue example, and its documentation are available under the [MIT license](LICENSE). The finished film, its soundtrack, and the images and animation in `media/` are excluded. The repository contains no production recordings or footage from either reference.
