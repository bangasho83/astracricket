# Astra Cricket

[Play Cut Shot Cricket](https://cut-shot-chase-24.omair-bangash.chatgpt.site/) or open `index.html` locally in a modern browser. Chase 24 runs from 12 deliveries with three wickets in hand.

Tap to start. In portrait mode, use the five on-screen shot buttons. The guide suggests a shot and shows when to tap. On a keyboard, press Space to start, Q/W/E for off drive, straight drive and leg drive, or A/D for off cut and leg cut.

## Development

The editable HTML, CSS, JavaScript and embedded game assets live in `index.html`. Gameplay edits take effect on reload. The large `const assets` line is generated. The illustrated players are in `art/` and the four bowler sprite pages are in `pages/`.

To repack sprites after editing artwork, install Python 3 and Pillow and run `python3 art/build.py` from the repository root. This updates the generated sprite declaration in place.

To regenerate the bowler pages first, use a Linux C++17 toolchain and Pillow.

```sh
g++ -std=c++17 -O3 art/render.cpp -o rig
python3 art/bake.py pace
python3 art/build.py
```

The animation uses 180 frames spaced 16 ms apart. Frame 90 transfers the ball to the flight simulation. If the hand position changes, use the projected release coordinates printed by the renderer to update `release` in the game.

## Checks

Use Node.js 20 or later. The canvas test requires a local development dependency.

```sh
npm install --no-save --package-lock=false @napi-rs/canvas@0.1.100
node art/check.cjs
node art/soundcheck.cjs
node art/gamecheck.cjs
```

## Sound

The playable game includes processed cricket bat contacts from supplied footage and mixed stadium, turf and wood effects from [Mixkit](https://mixkit.co/license/#sfxFree). The wood effects simulate a broken wicket. Third-party material remains subject to its own rights and license terms.

Raw recordings are excluded. The optional audio processing scripts require Python, NumPy, SciPy, FFmpeg and separately obtained inputs. The game and sprite build work without these inputs.
