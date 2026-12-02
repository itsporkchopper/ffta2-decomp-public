"""Check native MMIO bit-fields with pycparser from the native venv."""
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE.parent))
from references.emit import Index, emit  # noqa: E402
from references.parse import parse  # noqa: E402
from references.types import TypePass  # noqa: E402

GAME = """
typedef struct {
    unsigned int pad : 13;
    unsigned int window : 3;
    unsigned int rest : 16;
    unsigned char other_registers[0x46];
    struct { signed short blend : 6; unsigned short reserved : 10; };
} Display;
unsigned int clear_window(void) { return ((volatile Display *)0x04001000)->window = 0; }
int read_blend(void) { return ((volatile Display *)0x04001000)->blend; }
int step_blend(void) { return ((volatile Display *)0x04001000)->blend++; }
"""

DRIVER = """
#include <assert.h>
#include <stdio.h>
#include "khdays_references.h"

unsigned int khdays_spin_count;
unsigned char *khdays_window;
static unsigned int display = 0xa5a5ffff, blend = 0xe4be, loads, stores;

void khdays_spin_tick(void) { assert(0); }
void khdays_io_wide_record(khdays_ref a, unsigned int s)
{
    fprintf(stderr, "unexpected wide write: %u bytes at %x\\n", s, a);
    assert(0);
}
unsigned int khdays_io_load(khdays_ref a, unsigned int s)
{
    loads++;
    if (a == 0x04001000 && s == 4) return display;
    assert(a == 0x0400104a && s == 2);
    return blend;
}
void khdays_io_store(khdays_ref a, unsigned int s, unsigned int v)
{
    stores++;
    if (a == 0x04001000 && s == 4) display = v;
    else {
        assert(a == 0x0400104a && s == 2);
        blend = v;
    }
}

extern unsigned int clear_window(void);
extern int read_blend(void), step_blend(void);
int main(void)
{
    assert(clear_window() == 0 && display == 0xa5a51fff);
    assert(read_blend() == -2);
    assert(step_blend() == -2 && blend == 0xe4bf);
    assert(loads == 3 && stores == 2);
    puts("MMIO bit-fields: each access touches one register");
}
"""


def main():
    out = ROOT / "build" / "native" / "test" / "mmio_bitfields"
    out.mkdir(parents=True, exist_ok=True)
    ast = parse(GAME, "game.c")
    text, _ = emit(ast, TypePass().run(ast), Index())
    (out / "game.c").write_text(text)
    (out / "driver.c").write_text(DRIVER)
    (out / "khdays_data_area.h").write_text("")
    subprocess.run(["clang", "-std=gnu11", "-O1", "-fpack-struct=4", "-mms-bitfields",
                    "-I", str(ROOT / "port/compat"), "-I", str(out),
                    str(out / "game.c"), str(out / "driver.c"), "-o", str(out / "test")],
                   check=True)
    return subprocess.run([str(out / "test")]).returncode


if __name__ == "__main__":
    sys.exit(main())
