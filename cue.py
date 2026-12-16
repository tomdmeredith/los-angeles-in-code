"""A small playable reduction of the opening of Canyons. Python 3, no samples."""
import math
import wave
from array import array
from pathlib import Path
from sys import byteorder

RATE = 48000
PI2 = 2 * math.pi
# Each bar has twelve subdivisions. The downbeat at 1.50 lands on frame 36.
# These are picture times in seconds. Try moving the second pair to (0, 1.75).
BARS = [(-1, -0.62), (0, 1.50), (3, 7.80), (4, 9.98), (8, 18.54)]
# Root, bowed line, fifth or suspension, middle, upper, tension.
VOICES = [
    (28, 40, 47, 55, 59, 66),
    (28, 40, 47, 54, 59, 62),
    (36, 43, 48, 52, 59, 64),
    (35, 42, 47, 52, 54, 59),
]


def seconds(pulse):
    bar = pulse / 12
    for (a, t), (b, end) in zip(BARS, BARS[1:]):
        if a <= bar <= b:
            return t + (end - t) * (bar - a) / (b - a)
    raise ValueError("Pulse outside the tempo map")


def arrange():
    # Leave room before the pickup. Each entry is pulse, MIDI pitch and length.
    for p, n, length in [(-3, 52, 1.9), (-1, 54, 1), (0, 59, 8),
                         (0, 67, 9), (12, 66, 5), (18, 62, 5.5), (24, 64, 8)]:
        yield p, n, length, 0.55, "pluck"
    for p, n, length in [(0, 55, 7), (7, 54, 2), (9, 52, 6),
                         (24, 52, 6), (30, 55, 5.5), (36, 54, 7)]:
        yield p, n, length, 0.58, "sustain"
    for bar, (root, bow, fifth, mid, top, color) in enumerate(VOICES):
        base = bar * 12
        yield base, root, 12.13, 0.40, "sustain"
        for p, n, gain in [(0, root, 1.27), (4, fifth, 0.62),
                           (6, root, 0.82), (10, fifth, 0.74)]:
            yield base + p, n, 2, 0.44 * gain, "pluck"
        for p, n in [(0, mid), (2, top), (3, color), (5, top),
                     (6, mid), (9, top), (10, color)]:
            yield base + p, n, 1.94, 0.16, "pluck"
        yield base, bow, 11.83, 0.21, "sustain"


def render():
    mix = array("d", [0]) * (11 * RATE)
    for pulse, midi, length, gain, voice in arrange():
        start = round(seconds(pulse) * RATE)
        end = round(seconds(pulse + length) * RATE)
        hz = 440 * 2 ** ((midi - 69) / 12)
        for i in range(max(0, start), min(len(mix), end + RATE // 2)):
            t = (i - start) / RATE
            phase = PI2 * hz * t
            release = math.exp(-max(0, i - end) * 12 / RATE)
            if voice == "pluck":
                env = min(1, t / 0.005) * math.exp(-3.5 * t)
                tone = math.sin(phase) + 0.38 * math.sin(2.003 * phase) + 0.14 * math.sin(3 * phase)
            else:
                env = min(1, t / 0.13)
                tone = math.sin(phase) + 0.25 * math.sin(2 * phase + 0.2) + 0.15 * math.sin(3 * phase)
            mix[i] += tone * gain * env * release
    # Normalize without clipping and let the fourth bar ring out.
    peak = max(map(abs, mix))
    pcm = array("h", (round(x * 28000 / peak * min(1, (len(mix) - i) / 4800))
                      for i, x in enumerate(mix)))
    if byteorder != "little":
        pcm.byteswap()
    return pcm


if __name__ == "__main__":
    for bar in range(len(VOICES)):
        t = seconds(12 * bar)
        print(f"Bar {bar + 1}   {t:5.2f}s   nearest frame {round(24 * t)}")
    target = Path(__file__).resolve().parent / "out" / "opening.wav"
    target.parent.mkdir(exist_ok=True)
    samples = render()
    with wave.open(str(target), "wb") as file:
        file.setparams((1, 2, RATE, 0, "NONE", "uncompressed"))
        file.writeframes(samples.tobytes())
    print(target)
