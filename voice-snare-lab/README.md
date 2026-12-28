# Snare Lab

Sample-based drum voice for the Pērkons HD-01 voice map. It embeds three short
samples in the firmware (no SD card sample files): Clap, Rim and Snare.

- MODE 1 = Clap
- MODE 2 = Rim
- MODE 3 = Snare
- ALGO 1 = DRY (original), 2 = DUB (three decaying echoes, no pitch/filter change),
  3 = ROLL: the first four hits are one beat apart (at 5, 9, 13, 1 when started on
  step 5); after the first hit, sequencer retriggers are ignored while the roll is
  running. It does not accelerate by itself. PARAM2 shortens the delay, so the roll
  speeds up only when PARAM2 is turned. Pressing STOP ends the roll; the next trigger
  after that starts a new one.
- TUNE = playback speed / pitch
- DECAY = output envelope (fully right = no extra envelope)
- PARAM1 = TONE (simple low-pass, fully right = open)
- PARAM2 = SNAP + DRIVE + volume lift in ALGO 1/2; in ALGO 3 it sets the ROLL speed:
  left = one hit per beat (the 4-step grid), right = 16x faster (about 1/64 note).
- trigger note transposes

The samples were converted to mono 16-bit, 12 kHz, normalised and trimmed:
Clap 0.48 s, Rim 0.40 s, Snare 0.238 s (with a 20 ms fade).
They are included in this repository under the neutral names **Clap, Rim, Snare**,
provided by the author for this project. To rebuild the header from other WAV files:

```sh
python tools/make_snare_samples.py --clap CLAP.wav --rim RIM.wav --snare SNARE.wav
```

The shared `pk_vm_note_for()` voice-map note and the same cVoice interface and
voice-map arena as the other custom engines are used.
