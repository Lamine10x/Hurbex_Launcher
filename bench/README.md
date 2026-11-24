# Benchmark

Checks the budgets of AGENTS.md on the real window. A budget that is not met blocks the version.

## How to run it

```powershell
cmake --build --preset release
powershell -ExecutionPolicy Bypass -File bench/run.ps1 -Preset release
```

`-Preset debug` works too, but a debug build is not optimised: only the release numbers count
for the budgets. Do not touch the mouse or the keyboard while it runs (about 45 s).

`run.ps1` starts `hurbex.exe --demo --bench --bench-out=bench/results` and prints the CSV.
`--bench` always uses the 50 demo games and `demo.db`: the real library is never touched.

## What is measured (src/app/Bench.cpp)

| Phase | Duration | Measures |
|---|---|---|
| Start | — | `first_frame`: time between WinMain and the first frame (budget < 1 s) |
| Moving | 20 s | the carousel moves one card every 250 ms (to the last game, then back). Frame times between two frames of the same animation, `moving_fps`, `dropped_frames` (a frame that took 2 screen refreshes = 1 dropped), CPU of one core |
| Settle | 2 s | lets the last animation end (not measured) |
| Idle | 20 s | `idle_frames` (budget 0), `idle_cpu` (budget 0 %), `idle_working_set` and `idle_private_bytes` (budget ≤ 140 MiB: 90 aimed + 50 of margin since 2026-11-24) |

The result is written to `bench/results/<date>_<time>.csv`: one line per metric with its unit,
its budget and `pass` = yes / NO.

## Results full screen — 2026-11-24, reference PC (release, 1600 × 900 maximized)

Hurbex now opens maximized, with ten screens and the covers. Two costs were found and removed
(measured with `--windowed` too, which keeps the old 1280 × 800 window):
- MSAA 2x in the RmlUi DX11 renderer: every frame drawn twice over and resolved. Now 1 sample
  (`NUM_MSAA_SAMPLES` in `third_party/rmlui_backends/RmlUi_Renderer_DX11.h`).
- Two gradients (shade and glass) on every carousel card: now one pre-drawn picture
  (`assets/images/card-glass.tga`, `card-gloss.tga` for the grid; `scripts/make_ui_images.py`).
- The float of the chosen card lasted 5.6 s and drew frames into the idle phase: now 1.8 s.

| Metric | Before (111530) | After (2026-11-24_124606.csv) | Budget | Verdict |
|---|---|---|---|---|
| First frame | 2176 ms | 1686 ms (1072 ms warm) | < 1 s | ❌ |
| Frames per second, moving | 29.7 | **59.8** | 60 | ✅ (5 dropped frames over 20 s) |
| CPU while moving (one core) | 11.5 % | 11.1 % | ≤ 5 % | ❌ |
| Frames drawn while idle | 118 | 0 | 0 | ✅ |
| CPU while idle | 0.04 % | 0.000 % | 0 % | ✅ |
| Working set, idle | 110.3 MiB | 95.8 MiB | ≤ 140 MiB (90 aimed + 50 margin) | ✅ |
| Private bytes, idle | 89.9 MiB | 75.5 MiB | ≤ 140 MiB | ✅ |

The working set grows by about 9 MiB the first time every card has been shown, then stays the
same (graphics buffers kept by the driver for reuse, not a leak). Still open: the first frame
and the CPU while moving.

## Results after the simplification — 2026-11-19, reference PC (release)

Applied (decision of the project owner): the full-screen radial gradient of `#ambient-shade` and the
blurred `box-shadow` of the selected card were replaced by two small pre-drawn images
(`assets/images/*.tga`, drawn by `scripts/make_ui_images.py`). Same look, measured on screen.

| Metric | Before | After (2026-11-19_233358.csv) | Budget | Verdict |
|---|---|---|---|---|
| First frame | 755 ms | 555 ms | < 1 s | ✅ |
| Frames per second, moving | 29.7 | **58.6** | 60 | ✅ (17 dropped frames over 20 s) |
| Frame time p95 / p99 | 47.5 / 66.4 ms | 17.7 / 32.7 ms | — | — |
| CPU while moving (one core) | 6.0 % | 5.0 % | ≤ 5 % | ⚠️ on the limit |
| Frames drawn while idle | 0 | 0 | 0 | ✅ |
| CPU while idle | 0.000 % | 0.000 % | 0 % | ✅ |
| Working set, idle | 93.6 MiB | **68.1 MiB** | ≤ 90 MiB | ✅ |
| Private bytes, idle | 74.6 MiB | 49.0 MiB | ≤ 90 MiB | ✅ |

**Decisive gate: passed.** The two runs just before (233210, 233255: 57.6 and 56.0 fps, 39 and 53
idle frames) were made while someone used the PC: the third run recorded the mouse position and
the cursor did not move during the idle phase. Keep your hands off during the benchmark.

## Results before the simplification — 2026-11-19, reference PC (Intel UHD Graphics 600, 60 Hz screen)

| Metric | Debug | Release | Budget | Verdict (release) |
|---|---|---|---|---|
| First frame | 1199 ms | 755 ms | < 1 s | ✅ |
| Frames per second, moving | 29.8 | 29.7–31.8 | 60 | ❌ |
| Dropped frames over 20 s | 593 | 567 | — | ❌ (one frame out of two) |
| CPU while moving (one core) | — | 6.0 % | ≤ 5 % | ❌ (just over) |
| Frames drawn while idle | 0 | 0 | 0 | ✅ |
| CPU while idle | 0.000 % | 0.000 % | 0 % | ✅ |
| Working set, idle | 103.1 MiB | 93.6 MiB | ≤ 90 MiB | ❌ |
| Private bytes, idle | 80.2 MiB | 74.6 MiB | ≤ 90 MiB | ✅ |

The CPU is almost idle while the carousel moves (6 % of one core): **the graphics chip is the limit**.
Every frame takes a bit more than one screen refresh (16.7 ms), so Windows shows one image every
two refreshes: 30 fps.

Note: `idle_frames` was 0 in both reference runs but 8 and 16 in two of the experiment runs
(and 215 in the very first run). Something outside Hurbex (another window, a notification)
sometimes sends messages that look like input. To watch on other PCs: run the benchmark twice.

### What costs the most (release, one change at a time, CSS only)

| Change | Moving fps | Idle working set |
|---|---|---|
| None (current design) | 29.7 | 93.6 MiB |
| Without the full-screen radial gradient of the ambient background (`#ambient-shade`) | 58.7 | — |
| Without the blurred shadow of the selected card (`box-shadow`) | 59.4 | — |
| Without the glass reflection (`.gloss`) | 29.7 | — |
| Without the 3D tilt | 29.8 | — |
| Without the radial gradient AND the blurred shadow | 58.2 | 66.4 MiB |
| Plan B: opaque cards (also without the glass reflection) | 59.4 (0 dropped) | 63.7 MiB |

### Proposal (applied on 2026-11-19, see the results above)

1. Replace the full-screen `radial-gradient` of `#ambient-shade` by a small pre-drawn image
   (a 256 × 160 PNG vignette, stretched): a texture costs almost nothing to draw, a gradient
   is computed for every pixel of the window at every frame.
2. Replace the blurred `box-shadow` of the selected card (blur radius 40 dp) by a soft
   gradient under the card, or remove it.
3. Keep the glass reflection and the 3D tilt: they cost nothing measurable.
4. If 1 + 2 are not enough on the friends' PCs of week 8: plan B (opaque cards).

Points 1 and 2 also bring the idle working set from 93.6 to about 66 MiB (under the 90 MiB budget).

### Files in bench/results

| File | Run |
|---|---|
| 2026-11-19_151749.csv | debug, first run (an outside event made 215 idle frames; not reproduced) |
| 2026-11-19_151902.csv | debug, previous executable (build had failed) |
| 2026-11-19_152017.csv | **debug, reference** |
| 2026-11-19_152404.csv | release, before the "CPU while moving" metric |
| 2026-11-19_152531.csv | **release, reference** |
| 2026-11-19_152631.csv | release, without `#ambient-shade` |
| 2026-11-19_152715.csv | release, without `.gloss` |
| 2026-11-19_152759.csv | release, without `box-shadow` |
| 2026-11-19_152844.csv | release, without 3D tilt |
| 2026-11-19_152950.csv | release, without `#ambient-shade` and `box-shadow` |
| 2026-11-19_153034.csv | release, plan B (opaque cards) |
| 2026-11-19_233210.csv | release, after the simplification (PC in use during the idle phase) |
| 2026-11-19_233255.csv | release, after the simplification (PC in use during the idle phase) |
| 2026-11-19_233358.csv | **release, after the simplification, reference** (mouse checked still) |

## Tools for deeper analysis

Tracy https://github.com/wolfpld/tracy · Windows Performance Analyzer · RenderDoc https://renderdoc.org
