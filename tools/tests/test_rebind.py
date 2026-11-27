"""rebind.py: scoped renames and the proofs that reject a bad one."""
import os
import sys
import tempfile
import unittest
from pathlib import Path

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


if __name__ == "__main__":
    unittest.main()
