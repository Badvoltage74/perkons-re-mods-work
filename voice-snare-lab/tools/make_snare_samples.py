"""Generate src/m7/snare_samples.h for Snare Lab from three local WAV files.

Usage:
  python make_snare_samples.py --clap CLAP.wav --rim RIM.wav --snare SNARE.wav

The WAV files are not part of this repository. The output is mono 16-bit at
12 kHz, peak-normalised and trimmed to 0.48 s (Clap), 0.40 s (Rim) and
0.24 s target (the supplied WAV is 0.238 s long), with a 20 ms fade-out.
"""
import argparse
import wave
from pathlib import Path

RATE = 12000
ITEMS = (
    ("SN_CLAP", "clap", 0.48),
    ("SN_RIM", "rim", 0.40),
    ("SN_SNARE", "snare", 0.24),
)


def read_mono(path):
    w = wave.open(str(path), "rb")
    n, ch, sw, sr = w.getnframes(), w.getnchannels(), w.getsampwidth(), w.getframerate()
    raw = w.readframes(n)
    w.close()
    if sw not in (1, 2, 3):
        raise SystemExit("PCM 8, 16 or 24-bit WAV required")
    bits = 8 * sw
    mid = 1 << (bits - 1)
    vals = []
    for off in range(0, len(raw), sw * ch):
        acc = 0.0
        for c in range(ch):
            b = raw[off + c * sw: off + (c + 1) * sw]
            v = int.from_bytes(b, "little", signed=(sw != 1))
            acc += ((v - mid) if sw == 1 else v) / mid
        vals.append(acc / ch)
    return vals, sr


def resample(vals, sr, seconds):
    n = min(len(vals), int(sr * seconds))
    out_n = int(n * RATE / sr)
    out = []
    for i in range(out_n):
        t = i * sr / RATE
        j = int(t)
        f = t - j
        a = vals[j] if j < len(vals) else 0.0
        b = vals[j + 1] if j + 1 < len(vals) else a
        out.append(a + (b - a) * f)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--clap", required=True)
    ap.add_argument("--rim", required=True)
    ap.add_argument("--snare", required=True)
    ap.add_argument("--out", default=str(Path(__file__).resolve().parent.parent / "src" / "m7" / "snare_samples.h"))
    a = ap.parse_args()
    sources = {"clap": Path(a.clap), "rim": Path(a.rim), "snare": Path(a.snare)}
    parts = [
        "/* generated from the user's local WAV files; mono 16-bit, 12 kHz */",
        "#ifndef SNARE_SAMPLES_H",
        "#define SNARE_SAMPLES_H",
        "#include <stdint.h>",
        "#define SN_SAMPLE_RATE %du" % RATE,
        "",
    ]
    for name, key, seconds in ITEMS:
        vals, sr = read_mono(sources[key])
        vals = resample(vals, sr, seconds)
        peak = max(max(abs(x) for x in vals), 1e-9)
        vals = [x * (0.95 / peak) for x in vals]
        fade = min(len(vals), int(RATE * 0.02))
        for i in range(fade):
            vals[-1 - i] *= i / fade
        ints = [max(-32768, min(32767, int(x * 32767.0))) for x in vals]
        parts.append("#define %s_LEN %du" % (name, len(ints)))
        parts.append("static const int16_t %s[] = {" % name)
        for i in range(0, len(ints), 16):
            parts.append(",".join(str(v) for v in ints[i:i + 16]) + ",")
        parts.append("};")
        parts.append("")
        print(name, len(ints), "samples", round(len(ints) / RATE, 3), "s")
    parts.append("#endif")
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(parts) + "\n", encoding="utf-8")
    print("wrote", out)


if __name__ == "__main__":
    main()
