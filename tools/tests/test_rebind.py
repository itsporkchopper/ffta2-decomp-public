"""rebind.py: scoped renames and the proofs that reject a bad one."""
import os
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import rebind  # noqa: E402

SOURCE = """\
#include "types.h"
typedef struct { u8 pad[4]; u16 f4; } T;
typedef struct { u16 f4; u16 n; } Q;
#define HEAD(p) ((p)->f4)
extern u32 Other_Call(u32 a);
/* a comment mentioning a and f4 */
u32 Sample_Run(T *a, Q *q, u32 v)
{
    u32 r = 0;
    if (v) {
        u32 t = a->f4;
        r += t;
    } else {
        u32 t = q->f4;
        r += t + HEAD(a);
    }
    return r + Other_Call(v) + q->n;
}
typedef struct {
    struct { u16 f0; } *child;
    u16 f0;
} Nest;
u32 Sample_Nest(Nest *p) { return p->child->f0 + p->f0; }
static u32 v2;
u32 Sample_Early(void) { return v2; }
extern u32 v2;
static u32 v2 = 4;
u32 Sample_Read(void) { extern u32 v2; return v2; }
u32 Sample_Shadow(void) { static u32 v2 = 9; return v2; }
u32 Sample_Cache(void) { static u32 cached; return ++cached; }
u32 exportedCount;
"""


@unittest.skipUnless(os.path.exists(rebind.CLANG), "needs clang")
class RebindTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        (self.root / "include").mkdir()
        (self.root / "include/types.h").write_text(
            "typedef unsigned char u8;\ntypedef unsigned short u16;\ntypedef unsigned int u32;\n")
        self.path = self.root / "Sample_Run.c"
        self.path.write_text(SOURCE)
        self.model = rebind.FileModel(self.path, SOURCE, self.root)

    def run_rows(self, *rows):
        rows = [rebind.Row("Sample_Run", scope, old, new, 0) for scope, old, new in rows]
        edits, errors = rebind.plan_file(self.model, rows)
        return rows, edits, errors

    def proposed(self, *rows):
        rows, edits, errors = self.run_rows(*rows)
        self.assertEqual(errors, [])
        text = rebind.rewrite(SOURCE, edits)
        pairs = {(r.old, r.new) for r in rows}
        self.assertEqual(rebind.token_check(SOURCE, text, pairs), "")
        out = self.root / "proposed.c"
        out.write_text(text)
        self.assertEqual(rebind.ast_check(self.model.tree, rebind.clang_ast(out, self.root), pairs), "")
        return text

    def test_param_rename_leaves_other_bindings_and_comments(self):
        text = self.proposed(("param", "a", "actor"))
        self.assertIn("u32 Sample_Run(T *actor, Q *q, u32 v)", text)
        self.assertIn("u32 t = actor->f4;", text)
        self.assertIn("HEAD(actor)", text)                       # macro argument
        self.assertIn("extern u32 Other_Call(u32 a);", text)     # another function's parameter
        self.assertIn("/* a comment mentioning a and f4 */", text)

    def test_field_scope_picks_one_struct(self):
        text = self.proposed(("field:Q.f4", "f4", "count"))
        self.assertIn("typedef struct { u16 count; u16 n; } Q;", text)
        self.assertIn("u32 t = q->count;", text)
        self.assertIn("u32 t = a->f4;", text)
        self.assertIn("typedef struct { u8 pad[4]; u16 f4; } T;", text)

    def test_field_scope_spellings(self):
        want = self.proposed(("field:Q.f4", "f4", "count"))
        self.assertEqual(self.proposed(("field:Q", "f4", "count")), want)
        self.assertEqual(self.proposed(("Q.f4", "f4", "count")), want)

    def test_field_line_selects_nested_and_outer_fields_independently(self):
        text = self.proposed(("field:Nest.f0:line20", "f0", "frame"),
                             ("field:Nest.f0:line21", "f0", "count"))
        self.assertIn("struct { u16 frame; } *child;\n    u16 count;", text)
        self.assertIn("return p->child->frame + p->count;", text)
        broad = self.proposed(("field:Nest.f0", "f0", "value"))
        self.assertIn("return p->child->value + p->value;", broad)

    def test_decls_exposes_distinct_scopes_for_nested_and_outer_fields(self):
        self.assertEqual([self.model.scope_of(d) for d in self.model.named("f0")],
                         ["field:Nest.f0:line20", "field:Nest.f0:line21"])

    def test_field_of_a_globals_unnamed_struct(self):
        src = ('#include "types.h"\nextern struct { u16 f4; u16 n; } gThing;\n'
               'typedef struct { u16 f4; } T;\nu32 Sample_Get(T *t) { return gThing.f4 + t->f4; }\n')
        path = self.root / "Sample_Get.c"
        path.write_text(src)
        model = rebind.FileModel(path, src, self.root)
        row = rebind.Row("Sample_Get", "field:global:gThing.f4", "f4", "count", 0)
        edits, errors = rebind.plan_file(model, [row])
        self.assertEqual(errors, [])
        text = rebind.rewrite(src, edits)
        self.assertIn("extern struct { u16 count; u16 n; } gThing;", text)
        short = rebind.Row("Sample_Get", "field:gThing.f4", "f4", "count", 0)
        self.assertEqual(rebind.rewrite(src, rebind.plan_file(model, [short])[0]), text)
        self.assertIn("return gThing.count + t->f4;", text)

    def test_field_used_through_a_macro_body_is_renamed_there(self):
        text = self.proposed(("field:T.f4", "f4", "flags"))
        self.assertIn("#define HEAD(p) ((p)->flags)", text)
        self.assertIn("u32 t = q->f4;", text)

    def test_local_line_selects_one_of_two(self):
        text = self.proposed(("local:line14", "t", "count"))
        self.assertIn("u32 t = a->f4;\n        r += t;", text)
        self.assertIn("u32 count = q->f4;\n        r += count + HEAD(a);", text)
        both = self.proposed(("local", "t", "value"))
        self.assertEqual(both.count("value"), 4)

    def test_file_static_rename_follows_redeclarations_and_leaves_shadow(self):
        text = self.proposed(("static", "v2", "transitionOffset"))
        self.assertIn("static u32 transitionOffset;", text)
        self.assertIn("Sample_Early(void) { return transitionOffset; }", text)
        self.assertIn("extern u32 transitionOffset;\nstatic u32 transitionOffset = 4;", text)
        self.assertIn("Sample_Read(void) { extern u32 transitionOffset; return transitionOffset; }", text)
        self.assertIn("Sample_Shadow(void) { static u32 v2 = 9; return v2; }", text)

    def test_file_static_selector_rejects_public_and_function_local_definitions(self):
        for old in ("exportedCount", "cached"):
            with self.subTest(old=old):
                _, edits, errors = self.run_rows(("static", old, "count"))
                self.assertEqual(edits, {})
                self.assertIn("no such binding", errors[0])

    def test_file_static_selector_rejects_redeclaration_in_header(self):
        (self.root / "include/private.h").write_text("static unsigned value;\n")
        path = self.root / "private.c"
        source = '#include "private.h"\nstatic unsigned value = 3;\n'
        path.write_text(source)
        model = rebind.FileModel(path, source, self.root)
        row = rebind.Row("Sample_Run", "static", "value", "counter", 0)
        edits, errors = rebind.plan_file(model, [row])
        self.assertEqual(edits, {})
        self.assertIn("a declaration is not spelled in this file", errors[0])

    def test_type_rename_is_whole_file(self):
        text = self.proposed(("typedef:file", "T", "Actor"))
        self.assertIn("} Actor;", text)
        self.assertIn("Sample_Run(Actor *a", text)

    def test_owner_names_another_functions_parameter(self):
        text = self.proposed(("param:Other_Call", "a", "id"))
        self.assertIn("extern u32 Other_Call(u32 id);", text)
        self.assertIn("Sample_Run(T *a,", text)

    def test_missing_binding_and_bad_scope_are_errors(self):
        _, _, errors = self.run_rows(("local", "a", "x1"), ("macro:P:param", "p", "ptr"),
                                     ("field:Q.pad", "pad", "x2"), ("type", "r", "x3"))
        self.assertEqual(len(errors), 4)
        self.assertIn("the file declares a as: param:Other_Call, param:Sample_Run", errors[0])
        self.assertIn("unsupported scope", errors[1])

    def test_capture_is_caught_by_the_ast_check(self):
        # Renaming t to r still parses, but `r += r` no longer reads the field value.
        rows, edits, errors = self.run_rows(("local", "t", "r"))
        self.assertEqual(errors, [])
        text = rebind.rewrite(SOURCE, edits)
        out = self.root / "captured.c"
        out.write_text(text)
        why = rebind.ast_check(self.model.tree, rebind.clang_ast(out, self.root), {("t", "r")})
        self.assertIn("differs", why)

    def test_name_problems(self):
        rows = [rebind.Row("Sample_Run", "param", "a", n, 0) for n in ("u32", "Other_Call", "HEAD", "p", "q")]
        probs = rebind.name_problems(rows, SOURCE, {"Other_Call"})
        self.assertEqual(len(probs), 3)          # p and q repeat words: left to the AST check
        self.assertIn("NEW is a macro of the file", probs[2])

    def test_reusing_a_field_name_in_another_struct_is_fine(self):
        text = self.proposed(("field:T.f4", "f4", "n"))
        self.assertIn("typedef struct { u8 pad[4]; u16 n; } T;", text)
        self.assertIn("return r + Other_Call(v) + q->n;", text)

    def test_token_check_rejects_unlisted_changes(self):
        self.assertIn("became", rebind.token_check("a = b + 1;", "a = c + 1;", {("a", "x")}))
        self.assertIn("became", rebind.token_check("a = b + 1;", "a = b + 2;", {("a", "x")}))
        self.assertEqual(rebind.token_check("a = b; /* a */", "x = b; /* a */", {("a", "x")}), "")
        self.assertIn("count", rebind.token_check("a = b;", "a = b; ", set()))

    def process_profile(self, source, old, new, scope="param", native=False):
        match = rebind.match
        relative = Path("src/main/Sample_Run.c")
        path = self.root / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(source)
        symbol = match.Sym("Sample_Run", "main", 0x02000000, 8, "function", "arm")
        image = struct.pack("<II", 0xe2800001, 0xe12fff1e)
        row = rebind.Row(symbol.name, scope, old, new, 0)
        with patch.object(match, "load_symbols", return_value={symbol.name: symbol}), \
                patch.object(match, "source_path", return_value=match.ROOT / relative), \
                patch.object(match, "grouped_c_sources", return_value={}), \
                patch.object(match, "module_image", return_value=(symbol.addr, image)), \
                patch.object(match, "load_relocs", return_value={}), \
                patch.object(match, "compile_src", wraps=match.compile_src) as compiler, \
                patch.dict(os.environ, {"REBIND_TMP": str(self.root / "out")}):
            (_, proposal, errors, count), = rebind.process([row], self.root, native)
        return proposal, errors, count, compiler.call_count

    def test_dual_profile_renames_same_binding_and_preserves_guarded_shadow(self):
        source = """\
unsigned Sample_Run(unsigned p, unsigned n)
{
#ifdef BUGFIX
    unsigned sum = p;
    { unsigned p = n + 1; sum += p; }
    return sum + p;
#else
    return p + n;
#endif
}
"""
        proposed, errors, count, _ = self.process_profile(source, "p", "record")
        self.assertEqual(errors, [])
        self.assertEqual(count, 4)
        self.assertIn("unsigned sum = record;", proposed)
        self.assertIn("{ unsigned p = n + 1; sum += p; }", proposed)
        self.assertIn("return sum + record;", proposed)
        self.assertIn("return record + n;", proposed)

    def test_dual_profile_leaves_a_distinct_alternate_local_alone(self):
        source = """\
unsigned Sample_Run(unsigned v)
{
#ifdef BUGFIX
    unsigned n = v + 2;
    return n;
#else
    unsigned n = v + 1;
    return n;
#endif
}
"""
        proposed, errors, count, _ = self.process_profile(source, "n", "count", "local")
        self.assertEqual(errors, [])
        self.assertEqual(count, 2)
        self.assertIn("unsigned n = v + 2;\n    return n;", proposed)
        self.assertIn("unsigned count = v + 1;\n    return count;", proposed)

    def test_dual_profile_catches_capture_in_the_guarded_ast(self):
        source = """\
unsigned Sample_Run(unsigned p)
{
#ifdef BUGFIX
    unsigned sum = p;
    { unsigned record = 2; return p + record + sum; }
#else
    return p + 1;
#endif
}
"""
        _, errors, _, _ = self.process_profile(source, "p", "record")
        self.assertEqual(len(errors), 1, errors)
        self.assertIn("BUGFIX", errors[0])
        self.assertIn("AST differs", errors[0])

    def test_dual_profile_refuses_a_shared_macro_token_for_distinct_bindings(self):
        source = """\
#define READ() (p)
unsigned Sample_Run(unsigned p)
{
#ifdef BUGFIX
    { unsigned p = 2; return READ(); }
#else
    return READ();
#endif
}
"""
        proposed, errors, _, _ = self.process_profile(source, "p", "record")
        self.assertIsNone(proposed)
        self.assertEqual(len(errors), 1, errors)
        self.assertIn("BUGFIX", errors[0])
        self.assertIn("also refers to another binding", errors[0])

    def test_dual_profile_distinguishes_distinct_macro_declaration_expansions(self):
        source = """\
#define DECLARE() unsigned p = n + 1
unsigned Sample_Run(unsigned n)
{
#ifdef BUGFIX
    { DECLARE(); return p + 1; }
#else
    { DECLARE(); return p; }
#endif
}
"""
        proposed, errors, _, _ = self.process_profile(source, "p", "record", "local")
        self.assertIsNone(proposed)
        self.assertEqual(len(errors), 1, errors)
        self.assertIn("BUGFIX", errors[0])
        self.assertIn("also refers to another binding", errors[0])

    def test_dual_profile_sees_guard_from_project_header(self):
        (self.root / "include/select.h").write_text(
            "#ifdef BUGFIX\n#define PICK(a, b) b\n#else\n#define PICK(a, b) a\n#endif\n"
        )
        source = '#include "select.h"\nunsigned Sample_Run(unsigned p) { return PICK(p, p); }\n'
        proposed, errors, count, _ = self.process_profile(source, "p", "record")
        self.assertEqual(errors, [])
        self.assertEqual(count, 3)
        self.assertIn("return PICK(record, record);", proposed)

    def test_unused_guarded_header_keeps_one_ast_profile(self):
        (self.root / "include/unused.h").write_text("#ifdef BUGFIX\n#define UNUSED 1\n#endif\n")
        source = "unsigned Sample_Run(unsigned p) { return p + 1; }\n"
        with patch.object(rebind, "clang_ast", wraps=rebind.clang_ast) as clang:
            _, errors, _, _ = self.process_profile(source, "p", "record")
        self.assertEqual(errors, [])
        self.assertEqual(clang.call_count, 2)

    def test_rename_cannot_introduce_the_build_macro_name(self):
        source = "unsigned Sample_Run(unsigned p) { return p + 1; }\n"
        proposed, errors, _, _ = self.process_profile(source, "p", "BUGFIX")
        self.assertIsNone(proposed)
        self.assertEqual(len(errors), 1, errors)
        self.assertIn("BUGFIX build macro", errors[0])

    def test_dual_profile_sees_line_spliced_guard(self):
        source = ("unsigned Sample_Run(unsigned p) {\n#ifdef BU"
                  + "\\" + "\nGFIX\n    return p + 2;\n#else\n    return p + 1;\n#endif\n}\n")
        proposed, errors, count, _ = self.process_profile(source, "p", "record")
        self.assertEqual(errors, [])
        self.assertEqual(count, 3)
        self.assertIn("return record + 2;", proposed)

    @unittest.skipUnless((rebind.match.TOOLS / "wibo").exists() and
                         (rebind.match.TOOLS / "mwccarm" / rebind.match.MWCC_DEFAULT /
                          "mwccarm.exe").exists(), "needs the native compiler")
    def test_dual_profile_verifies_native_original_and_guarded_objects(self):
        source = """\
unsigned Sample_Run(unsigned p)
{
#ifdef BUGFIX
    return p + 2;
#else
    return p + 1;
#endif
}
"""
        proposed, errors, count, native_calls = self.process_profile(source, "p", "record", native=True)
        self.assertEqual(errors, [])
        self.assertEqual(count, 3)
        self.assertIn("return record + 2;", proposed)
        self.assertEqual(native_calls, 3)

    def test_guarded_linked_content_ignores_debug_and_checks_relocation_referents(self):
        section = dict(name=".data", type=1, flags=3, align=4, size=4, off=0)
        debug = dict(name=".debug_info", type=1, flags=0, align=1, size=5, off=4)
        target = dict(name="privateOld", bind=0, shndx=1, value=0)
        source = self.root / "source.o"
        proposed = self.root / "proposed.o"

        def image(debug_bytes, referent):
            return bytes(4) + debug_bytes, [{"flags": 0}, section, debug], [], {1: [(0, 2, referent, None)]}

        with patch.object(rebind.match, "read_elf", side_effect=[
                image(b"first", target), image(b"other", dict(target, name="privateNew")),
                image(b"other", dict(target, value=4))]):
            original = rebind.linked_content(source)
            self.assertEqual(original, rebind.linked_content(proposed))
            self.assertNotEqual(original, rebind.linked_content(proposed))


    @unittest.skipUnless((rebind.match.TOOLS / "wibo").exists() and
                         (rebind.match.TOOLS / "mwccarm" / rebind.match.MWCC_DEFAULT /
                          "mwccarm.exe").exists(), "needs the native compiler")
    def test_group_checks_unchanged_sibling_from_one_compile(self):
        match = rebind.match
        relative_source = Path("src/main/Sample_Group.c")
        grouped_source = self.root / relative_source
        grouped_source.parent.mkdir(parents=True)
        grouped_source.write_text(
            "unsigned Sample_First(unsigned a) { return a + 1; }\n"
            "unsigned Sample_Second(unsigned a) { return a + 2; }\n")
        base = 0x02000000
        symbols = {
            "Sample_First": match.Sym("Sample_First", "main", base, 8, "function", "arm"),
            "Sample_Second": match.Sym("Sample_Second", "main", base + 8, 8, "function", "arm"),
        }
        # ARM ADD and BX for +1 and +3. The sibling is deliberately a mismatch.
        image = struct.pack("<4I", 0xe2800001, 0xe12fff1e, 0xe2800003, 0xe12fff1e)
        rows = [rebind.Row("Sample_First", "param", "a", "value", 0)]
        with patch.object(match, "load_symbols", return_value=symbols), \
                patch.object(match, "source_path", return_value=match.ROOT / relative_source), \
                patch.object(match, "grouped_c_sources", return_value={relative_source.as_posix(): list(symbols)}), \
                patch.object(match, "module_image", return_value=(base, image)), \
                patch.object(match, "load_relocs", return_value={}), \
                patch.object(match, "compiler_for", return_value=match.MWCC_DEFAULT), \
                patch.object(match, "compile_src", wraps=match.compile_src) as compile_src, \
                patch.dict(os.environ, {"REBIND_TMP": str(self.root / "out")}):
            (_, _, errors, _), = rebind.process(rows, self.root, True)
        self.assertEqual(len(errors), 1, errors)
        self.assertIn("NO MATCH Sample_Second", errors[0])
        self.assertEqual(compile_src.call_count, 1)


if __name__ == "__main__":
    unittest.main()
