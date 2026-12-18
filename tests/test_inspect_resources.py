import struct
import tempfile
import unittest
from pathlib import Path
from tools.inspect_resources import resources

class ResourceTests(unittest.TestCase):
    def test_table(self):
        payload = struct.pack("<III",2,28,999)+b"abcd"
        body = b"SPRT"+struct.pack("<I",len(payload))+payload
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/"data.win"
            p.write_bytes(b"FORM"+struct.pack("<I",len(body))+body)
            r=resources(p)["SPRT"]
            self.assertEqual(r["count"],2)
            self.assertEqual(r["in_chunk_pointers"],1)
