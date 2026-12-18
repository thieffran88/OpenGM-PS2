import struct
from pathlib import Path
pixels = bytearray()
for y in range(32):
    for x in range(32):
        pixels.extend((240, 200, 40, 128) if (x//8+y//8)%2 else (40, 100, 220, 128))
Path("test.ogt").write_bytes(struct.pack("<4sHHI",b"OGT1",32,32,len(pixels))+pixels)
