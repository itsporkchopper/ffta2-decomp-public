import unittest

from tools import search

HEAD = '#include "types.h"\nextern s32 get(void);\nextern void use(s32);\n'
SRC = HEAD + ("void subject(void)\n{\n    s32 g;\n    s32 x;\n    g = get();\n    use(g);\n"
              "    x = get();\n    use(x);\n}\n")


def merges(freeze):
    m = search.Search.__new__(search.Search)
    m.func = "subject"
    m.asr = False
    if freeze is not None:
        m.freeze = set(freeze)
    return sorted(w for _, w in m.mutations(SRC) if w.startswith("merge local"))


class MergeFreezeTests(unittest.TestCase):
    def test_merges_offered_without_freeze(self):
        self.assertEqual(merges([]), ["merge local x into g (line 7)"])
        # trial.py builds a Search without __init__, so no freeze attribute.
        self.assertEqual(merges(None), ["merge local x into g (line 7)"])

    def test_frozen_local_not_merged_into_unfrozen(self):
        # x's values would live in g, which type mode may then narrow.
        self.assertEqual(merges(["x"]), [])

    def test_merge_into_frozen_survivor_kept(self):
        self.assertEqual(merges(["g"]), ["merge local x into g (line 7)"])
        self.assertEqual(merges(["g", "x"]), ["merge local x into g (line 7)"])


if __name__ == "__main__":
    unittest.main()
