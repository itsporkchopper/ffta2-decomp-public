import unittest

from tools import search


def folds(source):
    m = search.Search.__new__(search.Search)
    m.func = "subject"
    m.asr = False
    return [t for t, w in m.mutations(source) if w.startswith("fold")]


HEAD = '#include "types.h"\nextern u8 *get(void);\nextern void use(void *);\ntypedef struct { s32 a, b; } S;\n'


class FoldTests(unittest.TestCase):
    def test_folds_offset_into_same_typed_base(self):
        src = HEAD + "void subject(void)\n{\n    u8 *p;\n    p = get() + 0xaa0;\n    use(p + 0x1000);\n    use(p + 0x1000);\n}\n"
        out = folds(src)
        self.assertEqual(len(out), 1)
        self.assertIn("p = get() + 0x1aa0;", out[0])
        self.assertIn("use(p);", out[0])
        self.assertNotIn("p + 0x1000", out[0])

    def test_rejects_base_of_another_type(self):
        # S * scales by sizeof(S): folding into the u8 * base would change the value.
        src = HEAD + "void subject(void)\n{\n    S *p;\n    p = (S *)get() + 2;\n    use(p + 3);\n}\n"
        self.assertEqual([t for t in folds(src) if "p = (S *)get() + 0x5" in t], [t for t in folds(src)])
        src2 = HEAD + "void subject(void)\n{\n    S *p;\n    p = get() + 2;\n    use(p + 3);\n}\n"
        self.assertEqual(folds(src2), [])

    def test_rejects_when_a_use_is_not_v_plus_k(self):
        src = HEAD + "void subject(void)\n{\n    u8 *p;\n    p = get() + 4;\n    use(p + 8);\n    use(p);\n}\n"
        self.assertEqual(folds(src), [])

    def test_rejects_mixed_offsets_and_address_taken(self):
        src = HEAD + "void subject(void)\n{\n    u8 *p;\n    p = get() + 4;\n    use(p + 8);\n    use(p + 16);\n}\n"
        self.assertEqual(folds(src), [])
        src2 = HEAD + "void subject(void)\n{\n    u8 *p;\n    p = get() + 4;\n    use(p + 8);\n    use(&p);\n}\n"
        self.assertEqual(folds(src2), [])


if __name__ == "__main__":
    unittest.main()


class InitSplitTests(unittest.TestCase):
    def test_split_and_join(self):
        src = HEAD + "void subject(u8 *a)\n{\n    u8 *p = get();\n    s32 n;\n    n = 3;\n    use(p + n);\n}\n"
        m = search.Search.__new__(search.Search)
        m.func = "subject"
        m.asr = False
        out = dict((w, t) for t, w in m.mutations(src))
        split = out["split p's initializer after the declarations"]
        self.assertIn("    u8 *p;\n    s32 n;\n    p = get();\n    n = 3;", split)
        join = out["join n's first assignment into its declaration"]
        self.assertIn("    s32 n = 3;\n    use(p + n);", join)


def merges(source):
    m = search.Search.__new__(search.Search)
    m.func = "subject"
    m.asr = False
    return [(w, t) for t, w in m.mutations(source) if w.startswith("merge")]


class MergeLocalTests(unittest.TestCase):
    def test_disjoint_locals_in_a_block_merge(self):
        src = HEAD + ("void subject(u8 *a)\n{\n    u32 n = a[0];\n    u32 s;\n    use(&a[n]);\n"
                      "    s = a[1];\n    use(&a[s]);\n}\n")
        out = merges(src)
        self.assertEqual([w for w, _ in out], ["merge local s into n (line 8)"])
        self.assertIn("    n = a[1];\n    use(&a[n]);", out[0][1])
        self.assertNotIn("u32 s;", out[0][1])

    def test_overlapping_initialized_or_escaped_locals_do_not_merge(self):
        overlap = HEAD + ("void subject(u8 *a)\n{\n    u32 n = a[0];\n    u32 s;\n    s = a[1];\n"
                          "    use(&a[n + s]);\n}\n")
        self.assertEqual(merges(overlap), [])
        init = HEAD + ("void subject(u8 *a)\n{\n    u32 n = a[0];\n    u32 s = a[1];\n    use(&a[n]);\n"
                       "    use(&a[s]);\n}\n")
        self.assertEqual(merges(init), [])
        esc = HEAD + ("void subject(u8 *a)\n{\n    u32 n = a[0];\n    u32 s;\n    use(&n);\n"
                      "    s = a[1];\n    use(&a[s]);\n}\n")
        self.assertEqual(merges(esc), [])

    def test_loop_inside_the_block_blocks_the_merge_but_an_enclosing_loop_does_not(self):
        inner = HEAD + ("void subject(u8 *a)\n{\n    u32 n = a[0];\n    u32 s;\n    for (;;) {\n"
                        "        use(&a[n]);\n        s = a[1];\n        use(&a[s]);\n    }\n}\n")
        self.assertEqual(merges(inner), [])
        outer = HEAD + ("void subject(u8 *a)\n{\n    for (;;) {\n        u32 n = a[0];\n        u32 s;\n"
                        "        use(&a[n]);\n        s = a[1];\n        use(&a[s]);\n    }\n}\n")
        self.assertEqual([w for w, _ in merges(outer)], ["merge local s into n (line 9)"])
