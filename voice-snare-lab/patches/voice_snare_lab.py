"""voice-snare-lab: a synthetic snare drum voice-map engine (no samples)."""
import os

from perkons import m4host, m7host
from perkons.patch import PatchError

TARGET = "v1.3.0"
SUMMARY = "Snare Lab: synthetic snare/clap/rim voice for voice-map"

MOD = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(MOD, "src", "m7")
SRC_M4 = os.path.join(MOD, "src", "m4")


def apply(p, arg=None):
    """arg: the voice slot (engine number, 5-16) it is installed in."""
    vm = p.shared.setdefault("voice_map", {"engines": {}})
    if "snare-lab" in vm["engines"]:
        raise PatchError("voice-map engine name snare-lab already taken")
    vm["engines"]["snare-lab"] = {
        "sources": [os.path.join(SRC, "snare_lab.c")],
        "include_dirs": [SRC],
        "build": "pk_sn_build",
        "slot": int(arg) if arg else None,
    }

    def needs_voice_map():
        if not p.shared["voice_map"].get("m7"):
            raise PatchError("voice-snare-lab is a voice-map engine: build it together with voice_map")

    p.on_finish(needs_voice_map)

    m7host.host(p).message("snare-tempo", "pk_sn_tempo")
    h = m4host.host(p)
    h.add([os.path.join(SRC_M4, "snare_m4.c")], [SRC_M4])
    h.redirect_call("main.call_key_poll", "pk_sn_tempo_poll", "main loop: Snare Lab sends the tempo")
