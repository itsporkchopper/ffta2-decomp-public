"""unitprops.py parsers on synthetic source text."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
import unitprops  # noqa: E402

GETTER = """typedef struct View {
    u32 slot;
    u8 a, b;
    u16 word;
    u8 pad6[2];
    u16 arr[3];
    u8 lo : 1;
    u8 hi : 1;
} View;

u32 Get(View *unit, s32 propertyId)
{
    switch (propertyId) {
    case 1: return unit->slot;
    case 2: return unit->b;
    case 3: return unit->word & 0x7fff;
    case 4: return (u32)unit->arr;
    case 5: return unit->arr[2];
    case 6: return unit->hi;
    case 7: return (u32)unit + 0x10;
    case 8: return *(s16 *)((u8 *)unit + 0x6);
    }
    return 0;
}
"""

SHARED = """typedef struct Rec {
    struct Other *other;
    u8 a;
    u8 pad5;
    u16 word;
    u8 bytes[0x10];
    Peer *peer;
} Rec;

u32 Get(Rec *rec, s32 id)
{
    switch (id) {
    case 1: return (u32)rec->other;
    case 2: return (u32)rec->bytes;
    case 3: return (u32)&rec->word;
    case 4: return rec->peer;
    case 5: return rec->bytes[3];
    }
    return 0;
}
"""

DISPATCH = """static inline s32 hf(s32 o, s32 m) { return (Unit_GetProperty(o, 8) & m) != 0; }
s32 D(S *scriptContext, u32 operationCode)
{
    switch (operationCode) {
    case 0x600: {
        ScriptVm_ReadArguments(scriptContext, gFmtA, &operationScratch.unitOperand);
        scriptContext->scriptResult = !hf(operationScratch.unitOperand, 1);
        return 2;
    }
    case 0x601: {
        ScriptVm_ReadArguments(scriptContext, gFmtB, &operationScratch.unitOperand, &operationScratch.l_d0);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0x4) = operationScratch.l_d0;
        return 2;
    }
    }
}
"""


class Layout(unittest.TestCase):
    def test_struct(self):
        lay = unitprops.struct_in(GETTER, "View")
        self.assertEqual(lay["slot"], (0, "u32", 1, None))
        self.assertEqual(lay["b"], (5, "u8", 1, None))
        self.assertEqual(lay["word"], (6, "u16", 1, None))
        self.assertEqual(lay["arr"], (10, "u16", 3, None))
        self.assertEqual(lay["lo"], (16, "u8", 1, 0))
        self.assertEqual(lay["hi"], (16, "u8", 1, 1))

    def test_fields(self):
        lay = unitprops.struct_in(GETTER, "View")
        got = {i: unitprops.field_of(e, lay) for i, e, _ in unitprops.cases(GETTER, 0, len(GETTER))}
        self.assertEqual(got, {
            1: "u32 +0x00", 2: "u8 +0x05", 3: "u16 +0x06 & 0x7fff", 4: "address +0x0a",
            5: "u16 +0x0e", 6: "bit 1 of u8 +0x10", 7: "address +0x10", 8: "s16 +0x06"})

    def test_pointer_fields(self):
        lay = unitprops.param_layout(SHARED, "Get")
        self.assertEqual(lay["other"], (0, "ptr", 1, None))
        self.assertEqual(lay["peer"], (0x18, "ptr", 1, None))
        got = {i: unitprops.field_of(e, lay) for i, e, _ in unitprops.cases(SHARED, 0, len(SHARED))}
        self.assertEqual(got, {
            1: "u32 +0x00", 2: "address +0x08", 3: "address +0x06", 4: "u32 +0x18",
            5: "u8 +0x0b"})

    def test_case_lines(self):
        lines = {i: ln for i, _, ln in unitprops.cases(GETTER, 0, len(GETTER))}
        self.assertEqual(lines[1], 14)
        self.assertEqual(lines[8], 21)


class Natives(unittest.TestCase):
    def test_blocks_and_stores(self):
        body = DISPATCH[DISPATCH.index("switch"):]
        got = [(n, ln) for n, _, ln in unitprops.blocks(body)]
        self.assertEqual(got, [(0x600, 2), (0x601, 7)])
        _, text, _ = list(unitprops.blocks(body))[1]
        m = unitprops.STORE.search(text)
        self.assertEqual((m.group(1), m.group(3), m.group(4)), ("u16", "operationScratch.unitOperand", "0x4"))


if __name__ == "__main__":
    unittest.main()
