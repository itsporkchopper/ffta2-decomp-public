"""ingest.py: a follow-up report keeps the earlier batch-log notes."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from ingest import merge_bullet  # noqa: E402

LOG = ["# Batch log", "- Batch 975 (far-big, 0/1): first pass found the loop", "  counter rotation.",
       "- Batch 976 (far-big, 1/1): other."]


class MergeBulletTest(unittest.TestCase):
    def test_new_batch_appended(self):
        lines, how = merge_bullet(LOG, 977, "Batch 977 (far-big, 1/1)", ["done."])
        self.assertEqual(how, "added")
        self.assertEqual(lines[-1], "- Batch 977 (far-big, 1/1): done.")

    def test_follow_up_keeps_earlier_notes(self):
        lines, how = merge_bullet(LOG, 975, "Batch 975 (far-big, 1/1)", ["matched with xray."])
        self.assertEqual(how, "merged")
        text = " ".join(l.strip() for l in lines[1:-1])
        self.assertIn("Batch 975 (far-big, 1/1): first pass found the loop counter rotation.", text)
        self.assertIn("matched with xray.", text)
        self.assertEqual(lines[-1], LOG[-1])

    def test_same_report_twice_is_unchanged(self):
        lines, how = merge_bullet(LOG, 975, "Batch 975 (far-big, 0/1)",
                                  ["first pass found the loop counter rotation."])
        self.assertEqual(how, "unchanged")
        self.assertEqual(lines, LOG)


if __name__ == "__main__":
    unittest.main()


class HyphenWrapTests(unittest.TestCase):
    def test_reingest_is_unchanged_when_an_old_fill_broke_a_hyphenated_word(self):
        note = "x " * 30 + "kept the owned-arena buffer"
        # an older fill broke at the hyphen: 'owned-' / 'arena'
        lines = ["- Batch 961 (far, 12/12): " + "x " * 23, "  " + "x " * 7 + "kept the owned-",
                 "  arena buffer"]
        out, how = merge_bullet(lines, 961, "Batch 961 (far, 12/12)", [note])
        self.assertEqual(how, "unchanged")
        self.assertEqual(out, lines)

    def test_new_fill_keeps_hyphenated_words_whole(self):
        notes = ["y " * 33 + "owned-arena"]
        out, _ = merge_bullet([], 961, "Batch 961 (far, 12/12)", notes)
        self.assertNotIn("owned-\n", out[-1])
        again, how = merge_bullet(out[-1].split("\n"), 961, "Batch 961 (far, 12/12)", notes)
        self.assertEqual(how, "unchanged")
