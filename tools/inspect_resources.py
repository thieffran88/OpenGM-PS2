"""Inspect candidate resource pointer tables in a local data.win."""
import argparse
import json
import struct
from tools.inspect_data import inspect

TAGS = {"SPRT", "TXTR", "TPAG", "OBJT", "ROOM", "CODE", "STRG"}

def resources(path):
    result = {}
    with open(path, "rb") as f:
        for c in inspect(path)["chunks"]:
            tag, start, size = c["tag"], c["offset"], c["size"]
            if tag not in TAGS:
                continue
            if size < 4:
                result[tag] = {"error": "missing count"}
                continue
            f.seek(start)
            count = struct.unpack("<I", f.read(4))[0]
            if count > (size-4)//4:
                result[tag] = {"error": "invalid candidate pointer count"}
                continue
            table_end = start + 4 + count*4
            valid = 0
            examples = []
            for i in range(count):
                ptr = struct.unpack("<I", f.read(4))[0]
                if table_end <= ptr < start+size:
                    valid += 1
                if i < 8:
                    examples.append(ptr)
            result[tag] = {"count": count, "in_chunk_pointers": valid,
                           "sample_offsets": examples}
    return result

if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("data_win")
    a = p.parse_args()
    print(json.dumps(resources(a.data_win), indent=2))
