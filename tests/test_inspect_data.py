import struct
import tempfile
import unittest
from pathlib import Path
from tools.inspect_data import inspect

class InspectTests(unittest.TestCase):
    def check(self, data):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "data.win"
            p.write_bytes(data)
            return inspect(p)

    def test_chunks(self):
        body = b"GEN8" + struct.pack("<I", 3) + b"abc"
        body += b"CODE" + struct.pack("<I", 0)
        result = self.check(b"FORM" + struct.pack("<I", len(body)) + body)
        self.assertEqual([c["tag"] for c in result["chunks"]], ["GEN8", "CODE"])
        self.assertEqual(result["chunks"][0]["offset"], 16)

    def test_truncated(self):
        with self.assertRaises(ValueError):
            self.check(b"FORM" + struct.pack("<I", 100))

    def test_invalid_chunk(self):
        with self.assertRaises(ValueError):
            self.check(b"FORM" + struct.pack("<I", 8) + b"CODE" + struct.pack("<I", 1))

if __name__ == "__main__":
    unittest.main()
