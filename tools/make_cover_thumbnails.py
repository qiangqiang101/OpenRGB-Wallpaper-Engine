"""Generate the cover image picker thumbnails embedded in the plugin.

Reads every preview image referenced by coverimages.md from CoverImages/ and
writes a small palette PNG to OpenRGB-Wallpaper-Engine-Plugin/CoverThumbnails/.
Run it after adding images to coverimages.md, then commit the new thumbnails:

    python tools/make_cover_thumbnails.py

Requires Pillow (pip install pillow).
"""

import re
import sys
from pathlib import Path

from PIL import Image

THUMB_SIZE = (192, 108)
PALETTE_COLORS = 256

root = Path(__file__).resolve().parent.parent
markdown = root / "coverimages.md"
source_dir = root / "CoverImages"
output_dir = root / "OpenRGB-Wallpaper-Engine-Plugin" / "CoverThumbnails"


def main() -> int:
    names = re.findall(r'<img src="[^"]*/CoverImages/([^"/]+)"', markdown.read_text(encoding="utf-8"))
    output_dir.mkdir(parents=True, exist_ok=True)

    missing = []
    for name in dict.fromkeys(names):
        source = source_dir / name
        if not source.is_file():
            missing.append(name)
            continue

        with Image.open(source) as image:
            image = image.convert("RGB")
            image.thumbnail(THUMB_SIZE, Image.Resampling.LANCZOS)
            image = image.quantize(colors=PALETTE_COLORS, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.FLOYDSTEINBERG)
            image.save(output_dir / (Path(name).stem + ".png"), optimize=True)

    print(f"Wrote {len(names) - len(missing)} thumbnails to {output_dir}")
    for name in missing:
        print(f"Missing source image: {source_dir / name}", file=sys.stderr)
    return 1 if missing else 0


if __name__ == "__main__":
    sys.exit(main())
