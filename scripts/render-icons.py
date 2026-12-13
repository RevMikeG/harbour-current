#!/usr/bin/env python3
from pathlib import Path
import cairosvg
from PIL import Image
root = Path(__file__).resolve().parents[1]
for size in (86,108,128,172):
    target = root / "icons" / f"{size}x{size}" / "harbour-current.png"
    target.parent.mkdir(parents=True, exist_ok=True)
    cairosvg.svg2png(url=str(root / "icons/harbour-current.svg"),write_to=str(target),output_width=size,output_height=size)
    with Image.open(target) as im:
        assert im.size == (size,size) and im.mode == "RGBA"
        assert im.getpixel((size-1,0))[3] == 0, "Rounded corner must be transparent"
        assert im.getpixel((size//2,size//2))[3] == 255, "Centre must be opaque"
        assert im.getchannel("A").getextrema() == (0,255)
    print(f"PASS {size}x{size}")
