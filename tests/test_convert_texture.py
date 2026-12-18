import tempfile
import unittest
import struct
from pathlib import Path
from PIL import Image
from tools.convert_texture import convert

class ConvertTests(unittest.TestCase):
    def test_rgba(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d)/"in.png"
            q = Path(d)/"out.ogt"
            im = Image.new("RGBA",(2,1))
            im.putdata([(255,0,0,255),(0,255,0,0)])
            im.save(p)
            convert(p,q)
            data=q.read_bytes()
            self.assertEqual(struct.unpack("<4sHHI",data[:12]),(b"OGT1",2,1,8))
            self.assertEqual(data[12:],bytes([255,0,0,128,0,255,0,0]))
