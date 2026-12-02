"""Compile a size assertion on a window-resident array with an inferred bound."""
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE.parent))
from references.emit import Index, emit  # noqa: E402
from references.parse import parse  # noqa: E402
from references.types import TypePass  # noqa: E402

SOURCE = """
typedef int (*Callback)(void);
extern int callback(void);
const Callback callbacks[] = { callback, callback };
typedef char CallbackTableSize[(sizeof(callbacks) == 8) ? 1 : -1];
"""


def main():
    ast = parse(SOURCE, "array.c")
    index = Index(ds_objects={"callbacks": 0x02100000}, object_sizes={"callbacks": 8})
    text, _ = emit(ast, TypePass().run(ast), index)
    with tempfile.TemporaryDirectory() as temporary:
        out = Path(temporary)
        (out / "array.c").write_text(text)
        (out / "khdays_data_area.h").touch()
        subprocess.run(["clang", "-std=gnu11", "-fsyntax-only", "-I", str(ROOT / "port/compat"),
                        "-I", str(out), str(out / "array.c")], check=True)
    print("Window array bounds preserve compile-time size assertions")


if __name__ == "__main__":
    main()
