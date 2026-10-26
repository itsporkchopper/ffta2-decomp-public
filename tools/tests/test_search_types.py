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


if __name__ == "__main__":
    unittest.main()
