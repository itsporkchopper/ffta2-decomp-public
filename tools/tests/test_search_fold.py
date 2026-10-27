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

    def test_split_does_not_cross_later_initializers(self):
        m = search.Search.__new__(search.Search)
        m.func = "subject"
        m.asr = False
        calls = HEAD + ("extern s32 ga(void);\nextern s32 gb(void);\n"
                        "s32 subject(void)\n{\n    s32 a = ga();\n    s32 b = gb();\n    return a + b;\n}\n")
        whys = [w for _, w in m.mutations(calls)]
        self.assertNotIn("split a's initializer after the declarations", whys)
        self.assertIn("split b's initializer after the declarations", whys)
        dep = HEAD + "s32 subject(void)\n{\n    s32 a = 1;\n    s32 b = a;\n    return a + b;\n}\n"
        self.assertNotIn("split a's initializer after the declarations", [w for _, w in m.mutations(dep)])
        lit = HEAD + "s32 subject(void)\n{\n    s32 a = get()[0];\n    s32 b = 0x10;\n    return a + b;\n}\n"
        self.assertIn("split a's initializer after the declarations", [w for _, w in m.mutations(lit)])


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


class MergeLoopShapeTests(unittest.TestCase):
    # codex-b's counterexample: `while (n-- > 0)` with the brace on the next
    # line; merging b into a would turn out 20 into 24.
    def test_allman_brace_loop_blocks_the_merge(self):
        src = HEAD + ("s32 subject(s32 n)\n{\n    s32 a;\n    s32 b;\n    s32 out;\n    a = 3;\n    out = 0;\n"
                      "    while (n-- > 0)\n    {\n        out += a;\n        b = 7;\n        out += b;\n    }\n"
                      "    return out;\n}\n")
        self.assertEqual(merges(src), [])

    def test_unbraced_and_multiline_header_loops_block_the_merge(self):
        unbraced = HEAD + ("s32 subject(s32 n)\n{\n    s32 a;\n    s32 b;\n    s32 out;\n    a = 3;\n    out = 0;\n"
                           "    while (n-- > 0)\n        out += a, b = 7, out += b;\n    return out;\n}\n")
        self.assertEqual(merges(unbraced), [])
        multi = HEAD + ("s32 subject(s32 n)\n{\n    s32 a;\n    s32 b;\n    s32 out;\n    a = 3;\n    out = 0;\n"
                        "    for (;\n         n > 0;\n         n--) {\n        out += a;\n        b = 7;\n        out += b;\n    }\n"
                        "    return out;\n}\n")
        self.assertEqual(merges(multi), [])
        do_allman = HEAD + ("s32 subject(s32 n)\n{\n    s32 a;\n    s32 b;\n    s32 out;\n    a = 3;\n    out = 0;\n"
                            "    do\n    {\n        out += a;\n        b = 7;\n        out += b;\n    } while (--n > 0);\n"
                            "    return out;\n}\n")
        self.assertEqual(merges(do_allman), [])

    def test_merge_after_a_closed_loop_still_allowed(self):
        src = HEAD + ("s32 subject(s32 n)\n{\n    s32 a;\n    s32 b;\n    s32 out;\n    a = 3;\n    out = 0;\n"
                      "    while (n-- > 0)\n    {\n        out += a;\n    }\n    b = 7;\n    out += b;\n"
                      "    return out;\n}\n")
        self.assertEqual([w for w, _ in merges(src)], ["merge local b into a (line 8)"])


class MergeUnbracedCommaTests(unittest.TestCase):
    # codex-b's second counterexample: unbraced loop body as a multi-line comma
    # expression; merging b into a turns probe(2) from 20 into 24.
    def test_unbraced_multiline_comma_body_blocks_the_merge(self):
        src = HEAD + ("s32 subject(s32 n)\n{\n    s32 a;\n    s32 b;\n    s32 out;\n    a = 3;\n    out = 0;\n"
                      "    while (n-- > 0)\n        out += a,\n        b = 7,\n        out += b;\n    return out;\n}\n")
        self.assertEqual(merges(src), [])

    def test_unbraced_loop_inside_an_inner_block_blocks_the_merge(self):
        src = HEAD + ("s32 subject(s32 n)\n{\n    s32 out = 0;\n    if (n) {\n        s32 a;\n        s32 b;\n"
                      "        a = 3;\n        while (n-- > 0)\n            out += a, b = 7, out += b;\n    }\n"
                      "    return out;\n}\n")
        self.assertEqual(merges(src), [])


class LocalStructObjectTests(unittest.TestCase):
    # tooie's report: `struct {...} w;` was taken for a typedef name, so w.*
    # accesses escaped the move rules and `w.a.a = 2;` crossed a call that
    # receives &w.a.
    def test_store_into_local_struct_does_not_cross_a_call_using_it(self):
        src = (HEAD + "extern void take(u8 *, void *);\n"
               "void subject(void)\n{\n    struct { struct { s32 a; } a; u8 buf34[4]; } w;\n"
               "    w.a.a = 2;\n    take(w.buf34, &w.a);\n    use(&w);\n}\n")
        self.assertNotIn("w", search.typedef_names(src))
        m = search.Search.__new__(search.Search)
        m.func = "subject"
        m.asr = False
        for t, why in m.moves(src):
            lines = [l.strip() for l in t.splitlines()]
            self.assertLess(lines.index("w.a.a = 2;"), lines.index("take(w.buf34, &w.a);"), why)


class FoldAssignmentSafetyTests(unittest.TestCase):
    HDR = "typedef struct { s32 tcnt; u8 small; u32 bf : 3; } LT;\n"

    def fold(self, first, nxt):
        text = (self.HDR + "void subject(s32 cnt, s32 p, u8 *q, u8 b)\n{\n    s32 x;\n    LT lt;\n"
                f"    {first}\n    {nxt}\n}}\n")
        m = search.Search.__new__(search.Search)
        m.func = "subject"
        got = [t.split("\n")[5].strip() for t, _ in m._fold_assignments(text.split("\n"), search.Source(text, "subject"))]
        return got[0] if got else None

    def test_inserted_assignment_is_parenthesized_next_to_operators(self):
        self.assertEqual(self.fold("lt.tcnt = cnt;", "if (cnt != 0) f(1);"), "if ((lt.tcnt = cnt) != 0) f(1);")
        self.assertEqual(self.fold("lt.tcnt = cnt;", "if (cnt == 2) f(1);"), "if ((lt.tcnt = cnt) == 2) f(1);")
        self.assertEqual(self.fold("lt.tcnt = cnt;", "if (p < cnt) f(1);"), "if (p < (lt.tcnt = cnt)) f(1);")
        self.assertEqual(self.fold("lt.tcnt = cnt;", "f(cnt + 1);"), "f((lt.tcnt = cnt) + 1);")

    def test_no_fold_where_the_use_may_not_run(self):
        self.assertIsNone(self.fold("lt.tcnt = cnt;", "if (p && cnt) f(1);"))
        self.assertIsNone(self.fold("lt.tcnt = cnt;", "if (p ? cnt : 0) f(1);"))
        self.assertIsNone(self.fold("lt.tcnt = cnt;", "if (p) f(cnt);"))
        self.assertIsNone(self.fold("lt.tcnt = cnt;", "while (x < cnt) x++;"))

    def test_no_fold_that_reorders_against_reads_or_calls(self):
        self.assertIsNone(self.fold("lt.tcnt = cnt;", "f(lt.tcnt, cnt);"))
        self.assertIsNone(self.fold("lt.tcnt = cnt;", "f(g(), cnt);"))

    def test_assignment_value_must_keep_the_right_side(self):
        self.assertIsNone(self.fold("lt.small = cnt;", "f(cnt);"))   # s32 into u8: truncates
        self.assertIsNone(self.fold("b = x;", "f(x);"))              # codex-b's fixture
        self.assertIsNone(self.fold("lt.bf = b;", "f(b);"))          # bitfield
        self.assertIsNone(self.fold("lt.small = 300;", "f(300);"))
        self.assertEqual(self.fold("lt.tcnt = b;", "f(1, b);"), "f(1, (lt.tcnt = b));")
        self.assertEqual(self.fold("lt.small = 0;", "*(u16 *)(q + 4) = 0;"), "*(u16 *)(q + 4) = (lt.small = 0);")


class InlineSafetyTests(unittest.TestCase):
    HDR = "typedef struct { s32 x, y; } E;\ntypedef struct { E arr[4]; } O;\nextern O glob;\n"

    def inlines(self, body):
        text = self.HDR + f"void subject(s32 n, O *o, u8 *q)\n{{\n{body}\n}}\n"
        m = search.Search.__new__(search.Search)
        m.func, m.asr = "subject", False
        return [d for _, d in m._inline_locals(text.split("\n"), search.Source(text, "subject"))]

    def test_types_must_agree(self):
        self.assertTrue(self.inlines("    E *e = &o->arr[n];\n    e->x = 1;\n    e->y = 2;"))
        self.assertFalse(self.inlines("    u8 *e = &o->arr[n];\n    e[1] = 1;\n    e[2] = 2;"))
        self.assertFalse(self.inlines("    u8 t = n >> 8;\n    g(t);\n    g(t);"))       # truncation
        self.assertFalse(self.inlines("    u32 t = 5;\n    g(t < n);\n    g(t);"))     # unsigned compare
        self.assertTrue(self.inlines("    s32 t = n >> 8;\n    g(t);\n    g(t);"))

    def test_uses_after_the_block_closes_need_a_fixed_address(self):
        loop = "    s32 i, t;\n    u8 buf[8];\n    u8 *a;\n    for (i = 0; i < 4; i++) {\n        {}\n    }\n"
        self.assertFalse(self.inlines("    s32 i, t;\n    for (i = 0; i < n; i++) {\n        t = i * 2;\n"
                                      "    }\n    g(t);\n    g(t);"))
        self.assertTrue(self.inlines(loop + "    {\n        a = buf + 2;\n    }\n    g(a);\n    g(a);"))


class ReassocTests(unittest.TestCase):
    def variants(self, body):
        text = f"void subject(u8 *p, s16 *h, s32 i, s32 j, void *v)\n{{\n{body}\n}}\n"
        m = search.Search.__new__(search.Search)
        m.func, m.asr = "subject", False
        return {t.split("\n")[2].strip() for t, _ in m._reassoc(text.split("\n"), search.Source(text, "subject"))}

    def test_subscripts_regroup_in_element_units(self):
        got = self.variants("    g(h[i * 2 + 1]);")
        self.assertIn("g((h + i * 2)[1]);", got)
        self.assertIn("g((h + 1)[i * 2]);", got)
        got = self.variants("    g(((u8 *)p)[0x1100e + i * 4]);")
        self.assertIn("g((((u8 *)p) + i * 4 + 0x11000)[0xe]);", got)
        self.assertIn("g(h[i + 1]);", self.variants("    g((h + i)[1]);"))

    def test_sums_regroup(self):
        self.assertIn("g(p + ((i << 5) + (j << 2)));", self.variants("    g(p + (i << 5) + (j << 2));"))
        self.assertIn("g(p + (i << 5) + (j << 2));", self.variants("    g(p + ((i << 5) + (j << 2)));"))

    def test_unknown_types_are_left_alone(self):
        self.assertEqual(self.variants("    g(q[i + 1]);"), set())        # q undeclared
        self.assertEqual(self.variants("    g(p[i + k]);"), set())        # k undeclared
        self.assertEqual(self.variants("    g((u8 *)v + i + j);"), {"g((u8 *)v + (i + j));"})


class FoldVolatileTests(unittest.TestCase):
    def fold(self, first, nxt):
        text = ("#define REG(a) (*(vu32 *)(a))\ntypedef struct { vu16 r; } HW;\nextern HW *hw;\n"
                "void subject(s32 n, u32 *q)\n{\n    u32 x;\n"
                f"    {first}\n    {nxt}\n}}\n")
        m = search.Search.__new__(search.Search)
        m.func = "subject"
        return [t for t, _ in m._fold_assignments(text.split("\n"), search.Source(text, "subject"))]

    def test_volatile_left_or_right_side_is_not_folded(self):
        self.assertEqual(self.fold("*(vu32 *)0x4000444 = 0;", "f(1, 0);"), [])     # read back
        # codex-b, func_ov000_01ffcab4: the zero shortcut must not skip the volatile check
        self.assertEqual(self.fold("*(vu32 *)0x4000444 = 0;", "*(vu32 *)0x4000440 = 0;"), [])
        self.assertEqual(self.fold("REG(0x4000448) = 0;", "f(1, 0);"), [])
        self.assertEqual(self.fold("hw->r = 0;", "f(1, 0);"), [])
        self.assertEqual(self.fold("x = REG(0x4000600);", "f(1, REG(0x4000600));"), [])
        self.assertEqual(len(self.fold("q[1] = 0;", "f(1, 0);")), 1)


class TopTestLoopTests(unittest.TestCase):
    def variants(self, body):
        text = f"void subject(s32 n, s32 *a)\n{{\n    s32 i, s;\n{body}\n}}\n"
        m = search.Search.__new__(search.Search)
        m.func = "subject"
        return [t for t, _ in m._top_test_loops(text.split("\n"), search.Source(text, "subject"))]

    def test_for_and_while_become_top_tested(self):
        got = self.variants("    for (i = 0; i < n; i++) {\n        s += a[i];\n    }")
        self.assertEqual(len(got), 1)
        self.assertIn("i = 0;\n    tl1: if (i < n) {\n        s += a[i];\n        i++;\n        goto tl1;\n    }", got[0])
        got = self.variants("    while (n) {\n        n--;\n    }")
        self.assertIn("tl1: if (n) {\n        n--;\n        goto tl1;\n    }", got[0])

    def test_loops_with_their_own_break_or_continue_are_left(self):
        self.assertEqual(self.variants("    while (n) {\n        if (a[n]) break;\n        n--;\n    }"), [])
        self.assertEqual(self.variants("    for (i = 0; i < n; i++) {\n        if (a[i]) continue;\n        s++;\n    }"), [])
        got = self.variants("    while (n) {\n        switch (a[n]) { case 1: break; }\n        n--;\n    }")
        self.assertEqual(len(got), 1)  # the break belongs to the switch


class ExternArrayGroupTests(unittest.TestCase):
    SRC = """#include "types.h"
typedef struct { s32 a; s32 b; } G;
extern G ga;
extern G gb;
extern s32 gc;
extern s32 unused_;
void subject(void)
{
    ga.a = gb.b + gc;
}
"""

    def test_singles_pairs_and_all_of_the_used_externs(self):
        m = search.Search.__new__(search.Search)
        m.func, m.asr, m.freeze, m.type_params = "subject", False, set(), False
        got = {w: t for t, w in m.mutations(self.SRC) if "as array" in w}
        self.assertEqual(sorted(got), sorted([
            "extern ga as array", "extern gb as array", "extern gc as array",
            "extern ga, gb as arrays", "extern ga, gc as arrays", "extern gb, gc as arrays",
            "extern ga, gb, gc as arrays"]))
        both = got["extern ga, gb as arrays"]
        self.assertIn("extern G ga[];", both)
        self.assertIn("ga[0].a = gb[0].b + gc;", both)
