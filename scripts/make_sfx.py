"""Makes the interface sounds of Hurbex (assets/sfx), as short mono 44.1 kHz WAV files.

Two kinds of sounds:
  - synthesised here (Hurbex's own work, MIT): the soft "tink" when the selection moves from one
    game to the next (bright and round, like a small glass bell), with a second pitch so a fast
    run of moves is not monotonous, and the rising chime when a game is launched;
  - taken from "GUI Sound Effects" by Lokif (CC0, https://opengameart.org/content/gui-sound-effects):
    silence trimmed, a short fade-out, made mono, peak at -6 dBFS.

Usage: python scripts/make_sfx.py <folder of the extracted Lokif pack>
The licence of every file is listed in assets/sfx/LICENCES.md.
"""
import math
import os
import sys
import wave

import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SFX = os.path.join(ROOT, 'assets', 'sfx')
RATE = 44100


def write(name, samples, peak_db=-6.0):
    samples = np.asarray(samples, dtype=np.float64)
    peak = np.abs(samples).max()
    if peak > 0:
        samples = samples / peak * (10 ** (peak_db / 20))
    data = (np.clip(samples, -1, 1) * 32767).astype('<i2').tobytes()
    path = os.path.join(SFX, name)
    with wave.open(path, 'wb') as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(RATE)
        w.writeframes(data)
    print(f'{name:28s} {len(samples) / RATE * 1000:5.0f} ms')


def bell(freq, seconds, decay, partials=((1.0, 1.0), (2.0, 0.22), (3.01, 0.08)), glide=0.0):
    """A sine "bell": a few partials, a 2 ms attack, an exponential decay."""
    t = np.arange(int(seconds * RATE)) / RATE
    f = freq * (1 + glide * np.minimum(t / 0.03, 1))  # tiny upward glide at the start
    phase = 2 * math.pi * np.cumsum(f) / RATE
    out = sum(a * np.sin(phase * ratio) for ratio, a in partials)
    attack = np.minimum(t / 0.002, 1)
    return out * attack * np.exp(-t / decay)


def tink(freq):
    # Short and soft: about 120 ms, most of the energy in the first 40 ms.
    return bell(freq, 0.12, 0.032, glide=0.03)


def chime():
    # Launch: C6 E6 G6 C7, 70 ms apart, each note rings 0.5 s (900 ms in all).
    notes = [1046.5, 1318.5, 1568.0, 2093.0]
    total = np.zeros(int(0.9 * RATE))
    for i, f in enumerate(notes):
        start = int(i * 0.07 * RATE)
        n = bell(f, 0.9 - i * 0.07, 0.22, partials=((1.0, 1.0), (2.76, 0.12), (5.4, 0.04)))
        total[start:start + len(n)] += n * (0.8 + 0.07 * i)
    fade = np.ones(len(total))
    fade[-int(0.15 * RATE):] = np.linspace(1, 0, int(0.15 * RATE))
    return total * fade


def from_pack(folder, name, max_ms, fade_ms=60):
    with wave.open(os.path.join(folder, name), 'rb') as w:
        ch, width, n = w.getnchannels(), w.getsampwidth(), w.getnframes()
        raw = np.frombuffer(w.readframes(n), dtype='<i2').astype(np.float64) / 32768
    if ch == 2:
        raw = raw.reshape(-1, 2).mean(axis=1)
    level = np.abs(raw)
    loud = np.where(level > level.max() * 0.02)[0]
    clip = raw[loud[0]:min(loud[-1] + 1, loud[0] + int(max_ms / 1000 * RATE))].copy()
    fade = min(int(fade_ms / 1000 * RATE), len(clip))
    clip[-fade:] *= np.linspace(1, 0, fade)
    return clip


def main():
    pack = sys.argv[1]
    # Own sounds.
    write('ui/move.wav', tink(1568.0), peak_db=-9)    # G6
    write('ui/move-2.wav', tink(1760.0), peak_db=-9)  # A6
    write('launch/chime.wav', chime(), peak_db=-5)
    # Lokif (CC0).
    write('ui/tap.wav', from_pack(pack, 'click_2.wav', 60))
    write('ui/switch.wav', from_pack(pack, 'click.wav', 90))
    write('ui/enter.wav', from_pack(pack, 'misc_menu.wav', 200))
    write('ui/deny.wav', from_pack(pack, 'negative_2.wav', 260))
    write('ui/arrange.wav', from_pack(pack, 'misc_menu_3.wav', 300))
    write('ui/dice.wav', from_pack(pack, 'misc_menu_4.wav', 760, fade_ms=200))
    write('ui/saved.wav', from_pack(pack, 'save.wav', 1200, fade_ms=300))
    write('notify/badge.wav', from_pack(pack, 'positive.wav', 1000, fade_ms=300))
    write('notify/ping.wav', from_pack(pack, 'misc_menu_2.wav', 700, fade_ms=200))


if __name__ == '__main__':
    main()
