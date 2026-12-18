"""Extract embedded PNG textures from a local GameMaker data file."""
import argparse
import struct
import zlib
from pathlib import Path
from tools.inspect_data import inspect

SIGNATURE = b"\x89PNG\r\n\x1a\n"

def png_end(data, start):
    pos = start + 8
    first = True
    while pos + 12 <= len(data):
        n, tag = struct.unpack_from(">I4s", data, pos)
        end = pos + 12 + n
        if end > len(data):
            return None
        if first and (tag != b"IHDR" or n != 13):
            return None
        first = False
        crc = struct.unpack_from(">I", data, end-4)[0]
        if zlib.crc32(data[pos+4:end-4]) != crc:
            return None
        if tag == b"IEND":
            return end if n == 0 else None
        pos = end
    return None

def extract(path, output):
    output = Path(output)
    output.mkdir(parents=True, exist_ok=True)
    count = 0
    with open(path, "rb") as f:
        for chunk in inspect(path)["chunks"]:
            if chunk["tag"] != "TXTR":
                continue
            f.seek(chunk["offset"])
            data = f.read(chunk["size"])
            pos = 0
            while True:
                start = data.find(SIGNATURE, pos)
                if start < 0:
                    break
                end = png_end(data, start)
                if end is None:
                    pos = start + 8
                    continue
                (output / f"texture_{count:04d}.png").write_bytes(data[start:end])
                count += 1
                pos = end
    return count

if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("data_win")
    p.add_argument("output")
    a = p.parse_args()
    print(f"Extracted {extract(a.data_win, a.output)} PNG textures")
