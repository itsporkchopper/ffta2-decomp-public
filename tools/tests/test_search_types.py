import unittest

from tools import search

SOURCE = """#include "types.h"
extern void use(s32 *p);
s32 subject(u32 a, u32 const *q, u32 arr[2], u16 *p)
{
    s32 plain;
    u32 counter = 0;
    s32 escaped;
    s32 paren;
    s32 twice, other;
    s32 frozen;
    volatile u32 vol;
    struct { s32 field; u32 more; } box;
    u32 shadow;
    {
        u32 shadow = 1;
        counter += shadow;
    }
    use(&escaped);
    use(&(paren));
    plain = a + counter + box.field + frozen;
    return plain;
}
"""


def model(type_params=False, freeze=()):
    # Slot generation is pure; no compiler or scoring workers are needed.
    result = search.Search.__new__(search.Search)
    result.func = "subject"
    result.asr = False
    result.type_params = type_params
    result.freeze = set(freeze)
    return result


def respelled(slots):
    lines = SOURCE.split("\n")
    return {lines[i].strip(): (cur, types) for i, _, _, cur, types in slots}


class TypeSlotTests(unittest.TestCase):
    def test_only_plain_unescaped_single_locals(self):
        got = respelled(model(freeze=["frozen"]).type_slots(SOURCE))
        sig = "s32 subject(u32 a, u32 const *q, u32 arr[2], u16 *p)"
        self.assertEqual(set(got), {"s32 plain;", "u32 counter = 0;", sig})
        self.assertEqual(got["s32 plain;"][1], ["u8", "s8", "u16", "s16", "u32"])
        # Without --type-params only the 32-bit scalar param, only narrowed.
        self.assertEqual(got[sig], ("u32", ["u8", "s8", "u16", "s16"]))

    def test_params_and_return_only_with_type_params(self):
        got = respelled(model(type_params=True, freeze=["frozen"]).type_slots(SOURCE))
        sig = "s32 subject(u32 a, u32 const *q, u32 arr[2], u16 *p)"
        # The signature line yields the return type and `u32 a` only: the
        # qualified pointer, the array and the plain pointer are skipped.
        slots = [s for s in model(type_params=True).type_slots(SOURCE)
                 if SOURCE.split("\n")[s[0]].strip() == sig]
        self.assertEqual([(SOURCE.split("\n")[i][a:b]) for i, a, b, _, _ in slots], ["s32", "u32"])
        self.assertIn(sig, got)

    def test_freeze_skips_named_locals_and_params(self):
        names = respelled(model(type_params=True, freeze=["plain", "a"]).type_slots(SOURCE))
        self.assertNotIn("s32 plain;", names)
        sig_slots = [s for s in model(type_params=True, freeze=["a"]).type_slots(SOURCE)
                     if s[0] == 2]
        self.assertEqual([s[3] for s in sig_slots], ["s32"])

    def test_wide_keeps_width_and_signedness(self):
        got = respelled(model(freeze=["frozen"]).type_slots(SOURCE, wide=True))
        self.assertEqual(set(got), {"s32 plain;", "u32 counter = 0;"})
        signed = got["s32 plain;"][1]
        self.assertEqual(signed[0], "signed long")
        self.assertTrue(all(t.startswith("enum {") and "2147483647" in t for t in signed[1:]))
        self.assertEqual(got["u32 counter = 0;"][1], ["unsigned long"])

    def test_wide_enumerator_names_are_unique_per_line(self):
        src = SOURCE.replace("    s32 frozen;\n", "    s32 frozen;\n    s32 second;\n")
        slots = model().type_slots(src, wide=True)
        enums = [types[1] for _, _, _, cur, types in slots if cur == "s32"]
        prefixes = {e.split()[2].rsplit("_", 1)[0] for e in enums}
        self.assertEqual(len(prefixes), len(enums))

    def test_respelled_source_changes_only_the_declaration(self):
        s = model()
        for i, a, b, _, types in s.type_slots(SOURCE, wide=True):
            lines = SOURCE.split("\n")
            new = lines[:]
            new[i] = lines[i][:a] + types[-1] + lines[i][b:]
            diff = [k for k in range(len(lines)) if lines[k] != new[k]]
            self.assertEqual(diff, [i])
            self.assertTrue(new[i].rstrip().endswith(";"))

    def test_locals_passed_to_address_taking_macros_are_escaped(self):
        src = ('#include "types.h"\nextern void put(u8 *, u8 *);\n'
               '#define CALC(a, b) put(&(a), \\\n    &b)\n'
               '#define PLAIN(a) ((a) + 1)\n'
               "void subject(void)\n{\n    u8 cr;\n    u8 cg;\n    u8 keep;\n"
               "    cr = 1;\n    cg = 2;\n    keep = PLAIN(3);\n    CALC(cr, cg);\n}\n")
        names = {src.split("\n")[i].strip() for i, _, _, _, _ in model().type_slots(src)}
        self.assertEqual(names, {"u8 keep;"})

    def test_locals_a_macro_body_takes_the_address_of_are_escaped(self):
        src = ('#include "types.h"\nextern void put3(u8 *, u8 *, u8 *);\n'
               '#define CALC(res) do { put3(&cr, &cg, \\\n    &cb); res = cr + cg + cb; } while (0)\n'
               "u32 subject(void)\n{\n    u8 cr;\n    u8 cg;\n    u8 cb;\n    u8 keep;\n    u32 out;\n"
               "    keep = 3;\n    CALC(out);\n    return out + keep;\n}\n")
        names = {src.split("\n")[i].strip() for i, _, _, _, _ in model().type_slots(src)}
        # out is only assigned (res = ...), never address-taken
        self.assertEqual(names, {"u8 keep;", "u32 out;"})

    def test_logical_and_binary_and_are_not_address_of(self):
        src = ('#include "types.h"\nextern void put(s32 *);\n'
               "void subject(s32 b)\n{\n    s32 r9;\n    s32 m;\n    s32 e;\n    s32 p;\n"
               "    r9 = b;\n    m = b & 3;\n    e = b;\n    p = 0;\n"
               "    if ((b & 2) && r9 != 0) m = m & e;\n    put(&p);\n    put(& (e));\n}\n")
        names = {src.split("\n")[i].strip() for i, _, _, _, _ in model().type_slots(src)}
        self.assertEqual(names, {"void subject(s32 b)", "s32 r9;", "s32 m;"})


PLAIN = """#include "types.h"
int subject(int idx, unsigned short n, const char *name)
{
    int f;
    unsigned cur = 0;
    signed int si;
    short int h;
    long int li;
    unsigned long ul;
    long long wide;
    unsigned char uc;
    unsigned a, b;
    f = idx + n + cur + si + h + li + ul + wide + uc + a + b;
    return f;
}
"""


class PlainIntSlotTests(unittest.TestCase):
    def slots(self, **kw):
        lines = PLAIN.split("\n")
        return {(lines[i].strip(), lines[i][a:b]): (cur, types)
                for i, a, b, cur, types in model(**kw).type_slots(PLAIN)}

    def test_plain_spellings_are_respelled_by_width(self):
        got = self.slots()
        self.assertEqual(got[("int f;", "int")], ("int", ["u8", "s8", "u16", "s16", "u32"]))
        self.assertEqual(got[("unsigned cur = 0;", "unsigned")][1], ["u8", "s8", "u16", "s16", "s32"])
        self.assertEqual(got[("signed int si;", "signed int")][1], ["u8", "s8", "u16", "s16", "u32"])
        self.assertEqual(got[("short int h;", "short int")][1], ["u8", "s8", "u16", "u32", "s32"])
        self.assertEqual(got[("long int li;", "long int")][1], ["u8", "s8", "u16", "s16", "u32"])
        self.assertEqual(got[("unsigned long ul;", "unsigned long")][1], ["u8", "s8", "u16", "s16", "s32"])

    def test_wider_and_char_types_and_multi_declarations_are_left(self):
        locals_ = {line for line, _ in self.slots() if not line.startswith("int subject")}
        self.assertEqual(locals_, {"int f;", "unsigned cur = 0;", "signed int si;", "short int h;",
                                   "long int li;", "unsigned long ul;"})

    def test_params_and_return(self):
        sig = "int subject(int idx, unsigned short n, const char *name)"
        narrow = {t for (line, t), v in self.slots().items() if line == sig}
        # Without --type-params only the 32-bit param is narrowed.
        self.assertEqual(narrow, {"int"})
        lines = PLAIN.split("\n")
        full = sorted(lines[i][a:b] for i, a, b, _, _ in model(type_params=True).type_slots(PLAIN)
                      if lines[i].strip() == sig)
        self.assertEqual(full, ["int", "int", "unsigned short"])

    def test_builtin_only_declarations_are_declarations(self):
        self.assertEqual(search.declared_names("unsigned x = 1"), ["x"])
        self.assertEqual(search.declared_names("short int h"), ["h"])
        self.assertEqual(search.declared_names("unsigned a, *b"), ["a", "b"])
        self.assertEqual(search.declared_names("const u32 *p"), ["p"])
        self.assertEqual(search.declared_names("x = 1"), [])

    def test_split_decls_keeps_builtin_type(self):
        lines = ["void f(void)", "{", "    unsigned a, b;", "}"]
        out = search.split_decls(lines, (2, 3))
        self.assertEqual(out[2:4], ["    unsigned a;", "    unsigned b;"])


class SignednessReachTests(unittest.TestCase):
    BEFORE = """s32 subject(s32 width, u8 *a)
{
    s32 off;
    s32 k;
    u8 b;
    off = a[0] & 63;
    k = a[1];
    b = a[2];
    a[k] = b;
    return ((s32)width - off - 20) / 2;
}
"""

    def test_flip_reaching_division_is_named(self):
        after = self.BEFORE.replace("    s32 off;", "    u32 off;")
        got = search.signedness_reaches(self.BEFORE, after, "subject")
        self.assertEqual(got, ["off (s32 -> u32; line 10)"])

    def test_index_only_use_and_narrow_flips_are_not_named(self):
        after = self.BEFORE.replace("    s32 k;", "    u32 k;").replace("    u8 b;", "    s8 b;")
        self.assertEqual(search.signedness_reaches(self.BEFORE, after, "subject"), [])

    def test_unchanged_is_not_named(self):
        self.assertEqual(search.signedness_reaches(self.BEFORE, self.BEFORE, "subject"), [])

class SplitDeclarationTypeTests(unittest.TestCase):
    SRC = """#include "types.h"
extern s16 get(void);
s32 subject(void)
{
    s32 minx, maxx;
    minx = maxx = get();
    return maxx - minx;
}
"""

    def test_type_mode_reaches_a_name_in_a_multi_declaration(self):
        import types
        m = model()
        m.ev = types.SimpleNamespace(
            many=lambda texts: [0 if "s16 maxx;" in t else 5 for t in texts],
            time_left=lambda: 1)
        m.consider = lambda *a: None
        text, cost = m.types(self.SRC, 5)
        self.assertEqual(cost, 0)
        self.assertIn("    s32 minx;\n    s16 maxx;", text)

    def test_split_is_dropped_when_no_respelling_helps(self):
        import types
        m = model()
        m.ev = types.SimpleNamespace(many=lambda texts: [5 for _ in texts], time_left=lambda: 1)
        m.consider = lambda *a: None
        self.assertEqual(m.types(self.SRC, 5), (self.SRC, 5))

class NarrowedLocalTests(unittest.TestCase):
    def test_narrowed_locals_but_not_params_or_widenings(self):
        before = "s32 subject(s32 p, u8 *a)\n{\n    s32 xe;\n    u8 b;\n    xe = a[0] << 12;\n    b = a[1];\n    return xe + b + p;\n}\n"
        after = before.replace("s32 subject(s32 p", "s32 subject(u8 p").replace("    s32 xe;", "    u8 xe;") \
            .replace("    u8 b;", "    u32 b;")
        self.assertEqual(search.narrowed_locals(before, after, "subject"), ["xe (s32 -> u8)"])

    def test_narrowed_local_shifted_past_int(self):
        before = "void subject(u32 *o, u32 a)\n{\n    u32 al;\n    al = a;\n    *o = (al << 24) | 1;\n}\n"
        after = before.replace("    u32 al;", "    u8 al;")
        self.assertEqual(search.narrowed_locals(before, after, "subject"),
                         ["al (u32 -> u8; 'al << 24' overflows int after promotion)"])
        cast = after.replace("(al << 24)", "((u32)al << 24)")
        self.assertEqual(search.narrowed_locals(before, cast, "subject"), ["al (u32 -> u8)"])
        for signed in ("(s32)", "(int)"):
            sc = after.replace("(al << 24)", f"({signed}al << 24)")
            self.assertEqual(search.narrowed_locals(before, sc, "subject"),
                             ["al (u32 -> u8; 'al << 24' overflows int after promotion)"])

if __name__ == "__main__":
    unittest.main()
