#!/usr/bin/env python3
"""Inspect a legally obtained GameMaker data.win without extracting assets."""
import argparse
import json
import os
import struct

def inspect(path):
    size = os.path.getsize(path)
    with open(path, "rb") as f:
        header = f.read(8)
        if len(header) != 8 or header[:4] != b"FORM":
            raise ValueError("Not a supported GameMaker FORM file")
        end = 8 + struct.unpack("<I", header[4:])[0]
        if end > size:
            raise ValueError("Truncated FORM")
        chunks = []
        while f.tell() < end:
            offset = f.tell()
            if end - offset < 8:
                raise ValueError("Incomplete chunk header")
            tag, length = struct.unpack("<4sI", f.read(8))
            if length > end - f.tell():
                raise ValueError("Chunk exceeds FORM bounds")
            chunks.append({"tag": tag.decode("ascii", errors="replace"),
                           "offset": f.tell(), "size": length})
            f.seek(length, 1)
        return {"file_size": size, "form_end": end, "chunks": chunks}

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("data_win")
    args = parser.parse_args()
    print(json.dumps(inspect(args.data_win), indent=2))
