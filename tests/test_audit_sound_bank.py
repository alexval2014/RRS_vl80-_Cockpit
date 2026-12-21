import tempfile
import unittest
import sys
import wave
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from audit_sound_bank import audit


class AuditTests(unittest.TestCase):
    def test_inventory(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d)
            with wave.open(str(p/"a.wav"), "wb") as w:
                w.setparams((1, 2, 8000, 0, "NONE", "not compressed"))
                w.writeframes(bytes(16000))
            (p/"b.wav").write_bytes((p/"a.wav").read_bytes())
            (p/"config.xml").write_text("<Config>" +
                "".join("<Sound><Filename>"+n+"</Filename></Sound>" for n in
                        ["a.wav","a.wav","b.wav","missing.wav"]) +
                "<Sound><Enabled>0</Enabled><Filename>off.wav</Filename></Sound></Config>")
            result = audit(p/"config.xml", p)
            self.assertEqual(result["enabled_bindings"], 4)
            self.assertEqual(result["disabled_bindings"], 1)
            self.assertEqual(result["unique_filename_strings"], 3)
            self.assertEqual(result["pcm_bytes_known"], 32000)
            self.assertEqual(result["identical_file_groups"], [["a.wav","b.wav"]])
            self.assertFalse(result["complete"])


if __name__ == "__main__":
    unittest.main()
