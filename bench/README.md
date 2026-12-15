# Benchmark

Checks the performance budgets (see [CONTRIBUTING.md](../CONTRIBUTING.md)) on the real window.
A budget that is not met blocks the version.

## How to run it

From the console opened by `scripts\dev.bat`:

```powershell
cmake --preset release
cmake --build --preset release
powershell -ExecutionPolicy Bypass -File bench/run.ps1 -Preset release
```

Do not touch the mouse or the keyboard while it runs (about 45 s): any input during the idle phase
draws frames and spoils the result. `-Preset debug` works too, but only the release numbers count.

Add `-Showcase` to measure with the games of the showcase instead of the 50 demo games: they have
real covers and banners (downloaded once by `hurbex.exe --showcase`), so the cover reflections and
the background behind Home are measured too. The demo games have no picture at all.

`run.ps1` starts `hurbex.exe --demo --bench --bench-out=bench/results` and prints the CSV.
`--bench` always uses the 50 demo games and `demo.db`: the real library is never touched.
The results go to `bench/results/<date>_<time>.csv` (one line per metric with its unit, its
budget and `pass` = yes / NO). This folder is not committed.

## What is measured (src/app/Bench.cpp)

| Phase | Duration | Measures |
|---|---|---|
| Start | — | `first_frame`: time between WinMain and the first frame (budget < 1 s) |
| Moving | 20 s | The carousel moves one card every 250 ms: `moving_fps`, `dropped_frames` (a frame that took 2 screen refreshes), CPU of one core |
| Settle | 2 s | Lets the last animation end (not measured) |
| Idle | 20 s | `idle_frames` (budget 0), `idle_cpu` (budget 0 %), `idle_working_set` and `idle_private_bytes` (budget ≤ 140 MiB, 90 aimed) |

## Reference numbers

Reference PC: Intel UHD Graphics 600, 60 Hz screen. Release build, window maximized
(1600 × 900), 2026-11-24.

| Metric | Result | Budget | Verdict |
|---|---|---|---|
| First frame | 1686 ms (1072 ms warm) | < 1 s | ❌ still open |
| Frames per second, moving | 59.8 (5 dropped over 20 s) | 60 | ✅ |
| CPU while moving (one core) | 11.1 % | ≤ 5 % | ❌ still open |
| Frames drawn while idle | 0 | 0 | ✅ |
| CPU while idle | 0.000 % | 0 % | ✅ |
| Working set, idle | 95.8 MiB | ≤ 140 MiB (90 aimed) | ✅ |
| Private bytes, idle | 75.5 MiB | ≤ 140 MiB | ✅ |

The working set grows by about 9 MiB the first time every card has been shown, then stays the
same (graphics buffers kept by the driver, not a leak).

## What we learned

On a modest graphics chip, the GPU is the limit, not the CPU. What cost the most, measured one
change at a time:

- a `mask-image` on the reflection of every card (each one drawn apart, then masked, at every
  frame): 29.7 → 19.7 fps with the showcase's covers. Replaced by a reflection file per cover,
  faded in its own pixels (`CoverReflection.h`), 2026-12-15;
- a full-screen `radial-gradient` (computed for every pixel at every frame): replaced by a small
  pre-drawn picture (`assets/images/ambient-vignette.tga`);
- a blurred `box-shadow` under the selected card: replaced by a pre-drawn picture (`card-shadow.tga`);
- gradients on every carousel card: replaced by one picture (`card-glass.tga`, `card-gloss.tga`);
- MSAA in the RmlUi DX11 renderer: turned off (`NUM_MSAA_SAMPLES` in
  `third_party/rmlui_backends/RmlUi_Renderer_DX11.h`).

The glass reflection and the 3D tilt cost nothing measurable. The pictures are drawn by
`scripts/make_ui_images.py`.

## Tools for deeper analysis

Tracy https://github.com/wolfpld/tracy · Windows Performance Analyzer · RenderDoc https://renderdoc.org
