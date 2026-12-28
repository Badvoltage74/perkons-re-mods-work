import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
WORK = os.path.join(HERE, "work")
FW = os.path.join(WORK, "framework")
sys.path.insert(0, FW)
sys.path.insert(0, os.path.join(FW, "tests"))
sys.path.insert(0, os.path.join(FW, "tools"))

from perkons import catalog  # noqa: E402
from perkons.fwimage import Image  # noqa: E402
from build import build_image  # noqa: E402

with open(os.path.join(HERE, "last-build.json"), encoding="utf-8") as handle:
    saved = json.load(handle)

chosen, specs = catalog.check_selection(
    saved["options"] + saved["voices"], saved["version"], voices=saved["voices"]
)
tag = "mm-snare26"
titles = ", ".join(option["title"].lower() for option in chosen)
print("TAG", tag, "OPTIONS", len(saved["options"]), "VOICES", len(saved["voices"]))

stock = Image.load(os.path.join(FW, "firmware", "perkons_v1.3.0-0-force.img"))
out_dir = os.path.join(HERE, "out")
os.makedirs(out_dir, exist_ok=True)
out_path = os.path.join(out_dir, "perkons_v1.3.0-0-force.img")
obj_dir = os.path.join(out_dir, "obj")
os.makedirs(obj_dir, exist_ok=True)

built, patcher = build_image(
    stock,
    out_path,
    specs + ["version_stamp:" + tag],
    os.path.join(FW, "symbols", "v1.3.0-m7.json"),
    build_dir=obj_dir,
    extra_kwargs={"version_stamp": {"banner": "+ mod matrix: " + titles}},
)
with open(os.path.join(out_dir, "cave_symbols.json"), "w", encoding="utf-8") as handle:
    json.dump(patcher.cave_symbols, handle)
print("BUILT", out_path, "segments", [(s.name, len(s.data)) for s in built.segments])
