"""Convert PNG to experimental OGT1 linear GS PSMCT32 texture."""
import argparse
import struct
from pathlib import Path
from PIL import Image

def convert(source, target):
    with Image.open(source) as image:
        w, h = image.size
        if not (1 <= w <= 1024 and 1 <= h <= 1024):
            raise ValueError("Texture dimensions must be 1..1024")
        rgba = bytearray(image.convert("RGBA").tobytes())
        for i in range(3, len(rgba), 4):
            rgba[i] = (rgba[i] * 128 + 127) // 255
        Path(target).write_bytes(struct.pack("<4sHHI", b"OGT1", w, h, len(rgba)) + rgba)

if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("source")
    p.add_argument("target")
    a = p.parse_args()
    convert(a.source, a.target)
