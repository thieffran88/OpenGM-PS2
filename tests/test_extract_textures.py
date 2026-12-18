import struct
import tempfile
import unittest
import zlib
from pathlib import Path
from tools.extract_textures import extract, SIGNATURE

def chunk(tag, data):
    return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag+data))

class TextureTests(unittest.TestCase):
    def test_extract(self):
        png = SIGNATURE + chunk(b"IHDR", struct.pack(">IIBBBBB",1,1,8,6,0,0,0))
        png += chunk(b"IDAT", zlib.compress(b"\x00\xff\x00\x00\xff")) + chunk(b"IEND",b"")
        payload = b"prefix" + png + b"suffix"
        body = b"TXTR" + struct.pack("<I",len(payload)) + payload
        with tempfile.TemporaryDirectory() as d:
            p = Path(d)/"data.win"
            p.write_bytes(b"FORM"+struct.pack("<I",len(body))+body)
            out = Path(d)/"out"
            self.assertEqual(extract(p,out),1)
            self.assertEqual((out/"texture_0000.png").read_bytes(),png)
