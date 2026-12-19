"""Regression checks for the pinned character-table audit. Fetch references first."""

from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import audit_character_research as research


class CharacterResearchTests(unittest.TestCase):
    def test_reference_tables(self):
        result = research.audit(research.sources())
        self.assertEqual(result["checked_records"], 57)
        characters = {row["name"]: row for row in result["characters"]}
        self.assertEqual(characters["linda"]["id"], "0x04")
        self.assertIn("elbow", characters["linda"]["enemy_move_states"])
        self.assertEqual(characters["williams"]["move_list_pointer"],
                         characters["billy"]["move_list_pointer"])

    def test_corrupt_reference_is_rejected(self):
        with tempfile.TemporaryDirectory(prefix="dd2-reference-test-") as tmp:
            with patch.object(research, "CACHE", Path(tmp)):
                (Path(tmp) / "bank_02.asm").write_bytes(b"invalid reference")
                with self.assertRaisesRegex(ValueError, "Reference hash mismatch"):
                    research.sources()

    def test_changed_rom_is_rejected(self):
        rom = research.ROOT / "dd2.nes"
        if not rom.exists():
            self.skipTest("Local ROM not present")
        image = bytearray(rom.read_bytes())
        ref = research.sources()
        self.assertTrue(research.audit(ref, image)["rom_checked"])
        image[0x13952] ^= 1
        with self.assertRaisesRegex(ValueError, "differs at 1 checked records"):
            research.audit(ref, image)


if __name__ == "__main__":
    unittest.main()
