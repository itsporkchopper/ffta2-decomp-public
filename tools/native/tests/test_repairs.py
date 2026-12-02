"""Run the ABI repairs (emit.py: entry, prev-r0, regs, deref, const, global,
tail, struct return, a variadic definition's register entry) on a synthetic
source: rewrite it with a repair table, compile it with the window, run it.
Needs the native venv (pycparser):
    extern/native-venv/bin/python tools/native/tests/test_repairs.py
"""
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE.parent))
from references.emit import Index, emit  # noqa: E402
from references.parse import parse  # noqa: E402
from references.types import TypePass  # noqa: E402

GAME = r"""
typedef unsigned int u32;
typedef struct { u32 a, b; } S;

S *gp(u32 p) { return (S *)p; }
u32 caller_entry(u32 base);
u32 caller_entry(u32 base)
{
    extern S *gp_short(void);
    return gp_short()->a + gp_short()->b;
}

u32 mk(void) { return 5; }
u32 use1(u32 p) { return p + 100; }
u32 caller_prev(void)
{
    extern u32 use1_short(void);
    u32 v = mk();
    (void)v;
    return use1_short();
}

typedef struct { int x, y, z; } V3;
V3 mkv(int k) { V3 v; v.x = k; v.y = k + 1; v.z = k + 2; return v; }

u32 sum4(u32 a, u32 b, u32 c, u32 d) { return a + b * 10 + c * 100 + d * 1000; }
u32 caller_regs(u32 *base)
{
    extern u32 sum4_short(u32);
    return sum4_short(1);
}
u32 caller_deref(u32 *base)
{
    extern u32 use1_noarg(void);
    return use1_noarg();
}
u32 caller_const(void)
{
    extern u32 use1_noarg2(void);
    return use1_noarg2();
}
u32 caller_global(void)
{
    extern u32 use1_noarg3(void);
    return use1_noarg3();
}

int routed_narrow(unsigned short item, signed char offset) { return item + offset; }

u32 twice(u32 p) { return p * 2; }
void vt(u32 p) { twice(p); }
u32 caller_tail(u32 p)
{
    extern u32 vt_word(u32);
    return vt_word(p);
}

u32 read_slot(u32 *slot) { return *slot; }
u32 va_first(const char *fmt, ...) { return read_slot((u32 *)&fmt); }
"""

# a second file that declares mkv the out-pointer way (the DS passed the
# result's address in r0 either way): the call goes through mkv__khdays_out
GAME2 = r"""
typedef struct { int x, y, z; } V3;
extern void mkv(V3 *out, int k);
int caller_hidden(V3 *out) { mkv(out, 7); return out->x + out->y + out->z; }
"""

# the under-declared prototypes name the same functions on the DS; the test
# spells them apart and links them together (-alias)
REPAIRS = {
    ("caller_entry", "gp_short", 1): "entry", ("#need", "caller_entry", "gp_short", 1): [0],
    ("caller_entry", "gp_short", 2): "entry", ("#need", "caller_entry", "gp_short", 2): [0],
    ("caller_prev", "use1_short", 1): "prev-r0",
    ("caller_regs", "sum4_short", 1): "regs", ("#need", "caller_regs", "sum4_short", 1): [0],
    ("#regs", "caller_regs", "sum4_short", 1): ["const=3", "deref=0+4", "global=gWord+0"],
    ("caller_deref", "use1_noarg", 1): "deref", ("#need", "caller_deref", "use1_noarg", 1): [0],
    ("#deref", "caller_deref", "use1_noarg", 1): (0, 0),
    ("caller_const", "use1_noarg2", 1): "const:5",
    ("caller_global", "use1_noarg3", 1): "global:gWord",
}

# caller_regs: sum4 takes four words and the C passes one; r1 is a constant,
# r2 the word at the caller's r0 + 4, r3 a global the caller loaded.
# caller_deref: the callee's r0 is the word at the caller's r0. caller_const,
# caller_global: const and global as whole-site actions.

DRIVER = r"""
#include <pthread.h>
#include <stdio.h>
#include "window.h"
static int fails;
unsigned int khdays_io_load(khdays_ref a, unsigned int s) { (void)a; (void)s; return 0; }
void khdays_io_store(khdays_ref a, unsigned int s, unsigned int v) { (void)a; (void)s; (void)v; }
khdays_function_pointer khdays_function(khdays_ref r) { (void)r; return 0; }
extern unsigned int caller_entry(unsigned int), caller_prev(void), caller_tail(unsigned int);
extern unsigned int caller_regs(unsigned int), caller_deref(unsigned int), caller_const(void), caller_global(void);
static void expect(const char *what, unsigned int got, unsigned int want)
{
    printf("%s %s = %u (want %u)\n", got == want ? "ok:  " : "FAIL:", what, got, want);
    fails += got != want;
}
extern int caller_hidden(khdays_ref out);
extern unsigned int va_first__khdays_direct(unsigned int, unsigned int, unsigned int, unsigned int);
extern int routed_narrow(unsigned int item, int offset);
extern int (*khdays_route_routed_narrow)(unsigned int item, int offset);
static int replacement(unsigned int item, int offset) { return item * 10 + offset; }
static void *run(void *x)
{
    (void)x;
    unsigned int *s = window_host(0x02100000u, 8);
    s[0] = 30; s[1] = 12;
    unsigned int e = caller_entry(0x02100000u);
    printf("%s entry: gp_short()->a + gp_short()->b = %u (want 42)\n", e == 42 ? "ok:  " : "FAIL:", e); fails += e != 42;
    unsigned int p = caller_prev();
    printf("%s prev-r0: use1() gets mk()'s 5 = %u (want 105)\n", p == 105 ? "ok:  " : "FAIL:", p); fails += p != 105;
    unsigned int t = caller_tail(21);
    printf("%s tail: void vt returns twice()'s %u (want 42)\n", t == 42 ? "ok:  " : "FAIL:", t); fails += t != 42;
    unsigned int *g = window_host(0x02100200u, 4);
    g[0] = 7;
    expect("regs: sum4(1, const 3, [r0+4] 12, gWord 7)", caller_regs(0x02100000u), 1 + 30 + 1200 + 7000);
    expect("deref: use1([r0]) with [r0] = 30", caller_deref(0x02100000u), 130);
    expect("const: use1(5)", caller_const(), 105);
    expect("global: use1(gWord 7)", caller_global(), 107);
    expect("stock routed narrow arguments", routed_narrow(0x10001, 0xff), 0);
    khdays_route_routed_narrow = replacement;
    expect("replacement receives full words", routed_narrow(0x10001, 0xff), 655625);
    /* a variadic definition called through a function pointer (registers):
     * its first argument's address holds the argument */
    expect("variadic definition entered by registers", va_first__khdays_direct(0xf470, 0, 0, 0), 0xf470);
    int h = caller_hidden(0x02100100u);
    printf("%s struct return: mkv(out, 7) through the adapter = %d (want 24)\n", h == 24 ? "ok:  " : "FAIL:", h); fails += h != 24;
    return 0;
}
int main(void)
{
    if (window_init()) return 2;
    pthread_attr_t a; pthread_attr_init(&a);
    pthread_attr_setstack(&a, window_host(STACKS, STACKS_SIZE), STACKS_SIZE);
    pthread_t t; pthread_create(&t, &a, run, 0); pthread_join(t, 0);
    return fails != 0;
}
"""


def main():
    out = ROOT / "build" / "native" / "test" / "repairs"
    out.mkdir(parents=True, exist_ok=True)
    ast = parse(GAME, "game.c")
    tp = TypePass().run(ast)
    index = Index(repairs=REPAIRS, tails={"vt": "twice"}, word_results={"mk", "use1", "twice", "gp", "vt", "sum4"})
    index.hidden = {"mkv": True}
    index.variadic = {"va_first"}
    index.ds_objects = {"gWord": 0x02100200}
    text, _ = emit(ast, tp, index, "ft", routes={"routed_narrow"})
    (out / "game.c").write_text(text)
    ast2 = parse(GAME2, "game2.c")
    text2, _ = emit(ast2, TypePass().run(ast2), index, "fu")
    (out / "game2.c").write_text(text2)
    (out / "khdays_data_area.h").write_text("")
    (out / "driver.c").write_text(DRIVER)
    flags = ["-target", "arm64-apple-macos", "-std=gnu11", "-w", "-O1", "-fpack-struct=4",
             "-I" + str(ROOT / "port/compat"), "-I" + str(ROOT / "port/runtime"), "-I" + str(out)]
    for name in ("game.c", "game2.c", "driver.c"):
        subprocess.run(["clang", "-c"] + flags + [str(out / name), "-o", str(out / (name[:-2] + ".o"))], check=True)
    for name in ("window.c", "diag.c"):
        subprocess.run(["clang", "-c"] + flags[:5] + ["-I" + str(ROOT / "port/compat"), "-I" + str(out),
                        str(ROOT / "port/runtime" / name), "-o", str(out / (name[:-2] + ".o"))], check=True)
    exe = out / "test"
    subprocess.run(["clang", "-target", "arm64-apple-macos", "-o", str(exe)] + [str(out / n) for n in
                    ("game.o", "game2.o", "driver.o", "window.o", "diag.o")]
                   + ["-Wl,-alias,_gp,_gp_short", "-Wl,-alias,_use1,_use1_short", "-Wl,-alias,_vt,_vt_word",
                      "-Wl,-alias,_sum4,_sum4_short", "-Wl,-alias,_use1,_use1_noarg",
                      "-Wl,-alias,_use1,_use1_noarg2", "-Wl,-alias,_use1,_use1_noarg3"],
                   check=True)
    return subprocess.run([str(exe)]).returncode


if __name__ == "__main__":
    sys.exit(main())
