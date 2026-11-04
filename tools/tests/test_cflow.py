import unittest

from tools import cflow

HEAD = '#include "types.h"\nextern void f(s32, s32);\nextern s32 g(void);\ntypedef struct { s32 n; u8 *p; } T;\n'


def webs_of(m, name):
    return [w for w in m.real_webs() if m.web_var(w).name == name]


class WebTests(unittest.TestCase):
    def test_two_loops_give_two_webs_that_can_share_a_variable(self):
        src = HEAD + ("void subject(s32 n)\n{\n    s32 i;\n    s32 k;\n"
                      "    for (i = 0; i < n; i++) f(i, 0);\n"
                      "    for (k = 0; k < n; k++) f(k, 1);\n}\n")
        m = cflow.Model(src, "subject")
        wi, wk = webs_of(m, "i"), webs_of(m, "k")
        self.assertEqual((len(wi), len(wk)), (1, 1))
        self.assertNotIn(frozenset((wi[0], wk[0])), m.interfere)
        self.assertNotIn(wk[0], m.pinned)

    def test_one_variable_reused_by_two_loops_splits(self):
        src = HEAD + ("void subject(s32 n)\n{\n    s32 i;\n"
                      "    for (i = 0; i < n; i++) f(i, 0);\n"
                      "    for (i = 0; i < n; i++) f(i, 1);\n}\n")
        m = cflow.Model(src, "subject")
        self.assertEqual(len(webs_of(m, "i")), 2)

    def test_function_pointer_local_is_parsed_and_pinned(self):
        # func_02039838 holds a callback in a local (codex-b, 2026-11-03).
        src = HEAD + ("void subject(T *t, s32 n)\n{\n    void (*fn)(u32, u32) = (void (*)(u32, u32))t->p;\n"
                      "    s32 i;\n    for (i = 0; i < n; i++) fn(i, 0);\n}\n")
        m = cflow.Model(src, "subject")
        fn = next(v for v in m.vars if v.name == "fn")
        self.assertTrue(fn.escaped)
        self.assertEqual(fn.type, "void (*)(u32,u32)")
        self.assertEqual(len(webs_of(m, "i")), 1)

    def test_goto_loop_counter_is_one_web(self):
        src = HEAD + ("void subject(s32 n)\n{\n    s32 i;\n    i = 0;\n    goto c;\nb:\n    f(i, 0);\n"
                      "    i++;\nc:\n    if (i < n) goto b;\n}\n")
        m = cflow.Model(src, "subject")
        self.assertEqual(len(webs_of(m, "i")), 1)

    def test_values_live_together_interfere(self):
        src = HEAD + "void subject(void)\n{\n    s32 a;\n    s32 b;\n    a = g();\n    b = g();\n    f(a, b);\n}\n"
        m = cflow.Model(src, "subject")
        self.assertIn(frozenset((webs_of(m, "a")[0], webs_of(m, "b")[0])), m.interfere)

    def test_copy_from_a_dead_value_does_not_interfere(self):
        src = HEAD + "void subject(void)\n{\n    s32 a;\n    s32 b;\n    a = g();\n    b = a + 1;\n    f(b, 0);\n}\n"
        m = cflow.Model(src, "subject")
        self.assertNotIn(frozenset((webs_of(m, "a")[0], webs_of(m, "b")[0])), m.interfere)

    def test_store_through_pointer_is_a_use_and_field_address_no_escape(self):
        src = HEAD + ("void subject(T *t)\n{\n    T *p;\n    s32 x;\n    p = t;\n    *(u8 **)&p->p = 0;\n"
                      "    f(*(&x), 0);\n}\n")
        m = cflow.Model(src, "subject")
        p = next(v for v in m.vars if v.name == "p")
        x = next(v for v in m.vars if v.name == "x")
        self.assertFalse(p.escaped)
        self.assertTrue(x.escaped)
        self.assertEqual([o.kind for o in m.occs if o.var is p and o.tok >= 0], ["def", "use"])

    def test_switch_and_parameters(self):
        src = HEAD + ("s32 subject(s32 mode)\n{\n    s32 r;\n    switch (mode) {\n    case 1:\n        r = 2;\n"
                      "        break;\n    default:\n        r = 3;\n    }\n    return r;\n}\n")
        m = cflow.Model(src, "subject")
        self.assertEqual(len(webs_of(m, "r")), 1)          # both cases reach the return
        self.assertTrue(all(w in m.pinned for w in webs_of(m, "mode")))

    def test_unsupported_shapes_raise(self):
        src = HEAD + "void subject(void)\n{\n    s32 a;\n    a = 1;\n    s32 b;\n}\n"
        with self.assertRaises(cflow.Unsupported):
            cflow.Model(src, "subject")


class EmitTests(unittest.TestCase):
    SRC = HEAD + ("void subject(s32 n)\n{\n    s32 i;\n    s32 k;\n"
                  "    for (i = 0; i < n; i++) f(i, 0);\n"
                  "    for (k = 0; k < n; k++) f(k, 1);\n}\n")

    def test_identity_emission_is_the_source(self):
        m = cflow.Model(self.SRC, "subject")
        self.assertEqual(m.emit({}, ["i", "k"], {}), self.SRC)

    def test_rename_a_web_and_reorder(self):
        m = cflow.Model(self.SRC, "subject")
        wk = webs_of(m, "k")[0]
        out = m.emit({wk: "i"}, ["k", "i"], {})
        self.assertIn("    s32 k;\n    s32 i;\n", out)
        self.assertIn("for (i = 0; i < n; i++) f(i, 1);", out)

    def test_initialized_declarations_keep_their_order(self):
        # codex-b, func_ov003_0213ca88: 'E *e = pool->edges;' moved above
        # 'Pl *pool = ...;' read pool before it was set
        src = HEAD + ("void subject(T *t)\n{\n    T *a = t;\n    s32 b = a->n;\n    s32 c;\n"
                      "    c = b;\n    f(c, b);\n}\n")
        m = cflow.Model(src, "subject")
        self.assertEqual(m.init_names(), ["a", "b"])
        self.assertIn("    s32 c;\n    T *a = t;\n    s32 b = a->n;", m.emit({}, ["c", "a", "b"], {}))
        with self.assertRaises(ValueError):
            m.emit({}, ["b", "a", "c"], {})

    def test_fresh_variable(self):
        m = cflow.Model(self.SRC, "subject")
        wi = webs_of(m, "i")[0]
        out = m.emit({wi: "rv0"}, ["rv0", "i", "k"], {"rv0": "s32"})
        self.assertIn("    s32 rv0;\n    s32 i;\n    s32 k;\n", out)
        self.assertIn("for (rv0 = 0; rv0 < n; rv0++) f(rv0, 0);", out)


class MacroTests(unittest.TestCase):
    def test_expands_function_like_macros_in_the_body(self):
        src = HEAD + ("#define TWICE(x) { f((x), (x)); \\\n    f(1, (x)); }\n"
                      "void subject(s32 n)\n{\n    TWICE(n);\n    TWICE(n + 1);\n}\n")
        out = cflow.expand_macros(src, "subject")
        body = out[out.index("void subject"):]
        self.assertNotIn("TWICE", body)
        self.assertEqual(body.count("f((n + 1), (n + 1));"), 1)
        self.assertIn("#define TWICE", out)


class HolderTests(unittest.TestCase):
    def test_value_range_lets_a_narrow_value_live_in_another_int_type(self):
        src = HEAD + ("void subject(u16 c)\n{\n    u32 x;\n    u32 y;\n    x = c & 0x1f;\n    f(x, 0);\n"
                      "    y = c;\n    f(y - 1, 0);\n}\n")
        m = cflow.Model(src, "subject")
        wx, wy = webs_of(m, "x")[0], webs_of(m, "y")[0]
        self.assertEqual(m.web_range(wx), (0, 0x1f))
        self.assertTrue(m.can_hold(wx, "u8"))           # value fits, used as a whole call argument
        self.assertFalse(m.can_hold(wy, "u8"))          # 0..0xffff does not fit
        self.assertFalse(m.can_hold(wy, "s32"))         # fits, but y - 1 is unsigned arithmetic

    def test_a_store_that_may_truncate_keeps_its_type(self):
        src = HEAD + ("void subject(u8 a, u8 b)\n{\n    u8 x;\n    x = a + b;\n    f(x, 0);\n}\n")
        m = cflow.Model(src, "subject")
        w = webs_of(m, "x")[0]
        self.assertIsNone(m.web_range(w))
        self.assertFalse(m.can_hold(w, "s32"))          # s32 would keep 510 where u8 keeps 254

    def test_bit_packing_and_constant_compare_are_safe_uses(self):
        src = HEAD + ("void subject(u8 *o, u8 a, u8 b)\n{\n    u32 r;\n    u32 g;\n"
                      "    r = a & 0x1f;\n    g = b & 0x1f;\n    if (r > 0x1f) r = 0x1f;\n"
                      "    *(u16 *)o = r | (g << 5);\n}\n")
        m = cflow.Model(src, "subject")
        for w in webs_of(m, "r") + webs_of(m, "g"):
            self.assertTrue(m.can_hold(w, "s32"), m.web_var(w))

    def test_expression_paths_decide_cross_signedness_moves(self):
        src = HEAD + ("void subject(u16 c, s32 x)\n{\n    s32 g;\n    s32 v;\n    u32 w;\n    u32 al;\n"
                      "    u8 cr;\n    s32 y;\n"
                      "    g = c & 0xff;\n    cr = g + (x >> 12);\n"
                      "    v = c & 0xff;\n    y = (v - 5) / 2;\n"
                      "    w = c & 0xff;\n    y = w * 4096;\n"
                      "    al = c & 0xff;\n    f(al << 24, y + cr);\n}\n")
        m = cflow.Model(src, "subject")
        web = lambda n: webs_of(m, n)[0]
        self.assertTrue(m.can_hold(web("g"), "u32"))     # + then a store: same bits
        self.assertFalse(m.can_hold(web("v"), "u32"))    # (v - 5) / 2 divides an unsigned
        self.assertFalse(m.can_hold(web("w"), "s32"))    # w * 4096 could overflow an int
        self.assertFalse(m.can_hold(web("al"), "u8"))    # al << 24 overflows the promoted int
        self.assertTrue(m.can_hold(web("al"), "u16") is False)

    def test_cast_before_the_shift_makes_it_safe(self):
        src = HEAD + ("void subject(u16 c)\n{\n    u32 al;\n    al = c & 0xff;\n    f((u32)al << 24, 0);\n}\n")
        m = cflow.Model(src, "subject")
        self.assertTrue(m.can_hold(webs_of(m, "al")[0], "u8"))

    def test_pointer_held_by_another_pointer_type_gets_casts(self):
        src = HEAD + ("typedef struct { u8 *pal; } U;\nextern U data_u;\n"
                      "void subject(T *t)\n{\n    U *un;\n    un = &data_u;\n    f(*un->pal, 0);\n}\n")
        m = cflow.Model(src, "subject")
        w = webs_of(m, "un")[0]
        self.assertTrue(m.can_hold(w, "T *"))
        out = m.emit({w: "t2"}, ["un", "t2"], {"t2": "T *"})
        self.assertIn("t2 = (T *)(&data_u);", out)
        self.assertIn("f(*((U *)t2)->pal, 0);", out)

    def test_hoist_a_block_declaration(self):
        src = HEAD + ("void subject(u16 *pal)\n{\n    s32 i;\n    for (i = 0; i < 4; i++) {\n"
                      "        u16 p = pal[i];\n        f(p, i);\n    }\n}\n")
        m = cflow.Model(src, "subject")
        vid = next(v.id for v in m.vars if v.name == "p")
        self.assertIn(vid, m.hoistable())
        out = m.hoist(vid, "p")
        self.assertIn("    s32 i;\n    u16 p;\n", out)
        self.assertIn("        p = pal[i];\n        f(p, i);", out)
        cflow.Model(out, "subject")                     # still parses

class MacroRuleTests(unittest.TestCase):
    def test_only_macros_that_hide_definitions_or_locals_expand(self):
        src = HEAD + ("#define SS(x) ((T *)((x) + 0x20))\n#define CUR (i + 1)\n#define USE(x) (x + i)\n"
                      "#define SET(a, v) ((a) = (v))\nvoid subject(u8 *self)\n{\n    s32 i;\n"
                      "    SS(self)->n = CUR;\n    i = USE(3);\n    SET(i, 2);\n}\n")
        body = cflow.expand_macros(src, "subject").split("void subject")[1]
        self.assertIn("SS(self)->n", body)                 # pure expression over its argument
        self.assertIn("((i + 1))", body)                   # object-like, names a local
        self.assertIn("(3 + i)", body)                     # names a local of its own
        self.assertIn("((i) = (2))", body)                 # writes its argument

    def test_pointer_cast_chains_collapse(self):
        self.assertEqual(cflow.collapse_casts("f(((N *)((S *)((T *)n))), 1);"), "f(((N *)n), 1);")

    def test_a_cast_before_pointer_arithmetic_stays(self):
        # codex-b, func_ov011_021399fc: dropping (u8 *) moved byte 0x84 to
        # 0x84 * sizeof(Ent)
        src = "x = *(volatile u32 *)((u8 *)ent + 0x84);"
        self.assertEqual(cflow.collapse_casts(src), src)
        self.assertEqual(cflow.collapse_casts("p = (A *)((u8 *)q + n * 4);"), "p = (A *)((u8 *)q + n * 4);")
        # one operand: the inner conversion is redundant
        self.assertEqual(cflow.collapse_casts("p = (A *)((B *)q->r);"), "p = (A *)(q->r);")
        self.assertEqual(cflow.collapse_casts("p = (A *)((B *)(q + 1));"), "p = (A *)((q + 1));")

class SinkTests(unittest.TestCase):
    SRC = HEAD + ("void subject(u16 *pal)\n{\n    s32 i;\n    u16 p;\n    s32 q;\n"
                  "    for (i = 0; i < 4; i++) {\n        p = pal[i];\n        f(p, i);\n    }\n"
                  "    q = 1;\n    for (i = 0; i < 4; i++) {\n        f(q, i);\n        q = q + 1;\n    }\n}\n")

    def test_only_a_variable_dead_on_entry_to_its_one_block_sinks(self):
        m = cflow.Model(self.SRC, "subject")
        self.assertEqual([m.vars[v].name for v, k in m.sinkable()], ["p"])   # q carries a value round

    def test_sink_and_merge_with_the_first_value(self):
        m = cflow.Model(self.SRC, "subject")
        v, k = m.sinkable()[0]
        self.assertIn("    for (i = 0; i < 4; i++) {\n        u16 p;\n        p = pal[i];", m.sink(v, k))
        merged = m.sink(v, k, merge=True)
        self.assertIn("    for (i = 0; i < 4; i++) {\n        u16 p = pal[i];\n", merged)
        self.assertNotIn("    u16 p;\n    s32 q;", merged)
        cflow.Model(merged, "subject")

class RolesModeTests(unittest.TestCase):
    def test_annealing_finds_a_cheaper_valid_holder(self):
        import types
        from tools import search
        src = HEAD + ("void subject(s32 n)\n{\n    s32 i;\n    s32 k;\n"
                      "    for (i = 0; i < n; i++) f(i, 0);\n"
                      "    for (k = 0; k < n; k++) f(k, 1);\n}\n")
        seen = []

        def cost(t):
            seen.append(t)
            # pretend the ROM keeps one counter for both loops
            return 0 if "for (i = 0; i < n; i++) f(i, 1);" in t and "k = 0" not in t else 5
        s = search.Search.__new__(search.Search)
        s.func, s.asr, s.freeze, s.type_params = "subject", False, set(), False
        s.best_text, s.best_cost, s.log, s.on_improve, s.mode, s.gains = src, 5, lambda *a: None, None, "roles", {}
        clock = iter(range(10 ** 6))
        s.ev = types.SimpleNamespace(one=cost, many=lambda ts: [cost(t) for t in ts],
                                     time_left=lambda: 1 if next(clock) < 400 else 0,
                                     cache={})
        s.consider = lambda t, c, w: (setattr(s, "best_text", t), setattr(s, "best_cost", c)) if c < s.best_cost else None
        text, c = s.roles(src, 5)
        self.assertEqual(c, 0)
        # never a variant that gives n's or a live value's variable away
        self.assertTrue(all("subject(s32 n)" in t for t in seen))

class UnusedLocalTests(unittest.TestCase):
    def test_only_declarations_nothing_else_names_go(self):
        from tools import search
        t = "void f(s32 n)\n{\n    s32 a;\n    s32 rv3;\n    u8 *q;\n    s32 n2;\n    a = n;\n    n2 = a;\n    g(n2);\n}\n"
        out = search.unused_locals_removed(t, "f")
        self.assertNotIn("rv3", out)
        self.assertNotIn("u8 *q;", out)
        self.assertIn("    s32 a;\n    s32 n2;\n", out)

class NameRestoreTests(unittest.TestCase):
    def test_generated_locals_take_free_draft_names_not_fields(self):
        from tools import search
        t = "void f(void)\n{\n    s32 i2;\n    s32 i;\n    T *t3;\n    i2 = 0;\n    i = i2 + t3->i2;\n}\n"
        out = search.draft_names_restored(t, "f", {"i2": "i", "t3": "t"})
        self.assertIn("    s32 i2;\n    s32 i;\n    T *t;\n", out)   # i is taken: i2 stays
        self.assertIn("i = i2 + t->i2;", out)

if __name__ == "__main__":
    unittest.main()
