import tempfile
import unittest
from pathlib import Path
import sys
import xml.etree.ElementTree as ET

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from generate_sound_xml import generate


class SoundXmlTests(unittest.TestCase):
    def test_filter(self):
        with tempfile.TemporaryDirectory() as d:
            src, dst = Path(d)/"input.xml", Path(d)/"output.xml"
            src.write_text("<Config><Sound><Enabled>0</Enabled><Filename>missing.wav</Filename></Sound><Sound><Enabled>1</Enabled><SignalID>7</SignalID></Sound><Sound><SignalID>8</SignalID></Sound></Config>")
            self.assertEqual(generate(src, dst), (2, 1))
            root = ET.parse(dst).getroot()
            self.assertEqual([s.findtext("SignalID") for s in root.findall("Sound")], ["7", "8"])
            self.assertFalse(root.findall(".//Enabled"))
            self.assertNotIn("missing.wav", dst.read_text())

    def test_invalid_preserves_destination(self):
        with tempfile.TemporaryDirectory() as d:
            src, dst = Path(d)/"input.xml", Path(d)/"output.xml"
            dst.write_text("unchanged")
            for flag in ("2", "", "off"):
                src.write_text(f"<Config><Sound><Enabled>{flag}</Enabled></Sound></Config>")
                with self.assertRaises(ValueError):
                    generate(src, dst)
                self.assertEqual(dst.read_text(), "unchanged")
            with self.assertRaises(ValueError):
                generate(src, src)


if __name__ == "__main__":
    unittest.main()
