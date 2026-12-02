"""Declared linker constants must follow layout changes."""
import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import match


@unittest.skipUnless(
    (match.TOOLS / "wibo").exists()
    and (match.TOOLS / "mwccarm" / match.MWCC_DEFAULT / "mwccarm.exe").exists()
    and (match.EXTRACT / "arm9/arm9.bin").exists(),
    "needs native compilation and extracted ARM9",
)
class LinkerConstantTests(unittest.TestCase):
    def test_constructor_list_references_the_linker_symbol(self):
        template = """\
extern void (*ARM9_CTOR_START[])(void);
void __call_static_initializers(void)
{
    void (**p)(void) = %s;
    while (p != 0 && *p != 0) {
        (*p)();
        p++;
    }
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            source = Path(tmp) / "constructors.c"
            source.write_text(template % "ARM9_CTOR_START")
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                matched = match.check("__call_static_initializers", source, match.MWCC_DEFAULT, quiet=True)
            self.assertTrue(matched, output.getvalue())

            source.write_text(template % "(void (**)(void))0x0211b970")
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                matched = match.check("__call_static_initializers", source, match.MWCC_DEFAULT, quiet=True)
            self.assertFalse(matched, output.getvalue())
            self.assertIn("ARM9_CTOR_START", output.getvalue())
