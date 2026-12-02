"""Metal tests can refresh shader headers without runtime objects."""
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]


class NativeShadersTest(unittest.TestCase):
    def test_regenerates_stale_headers_without_a_link_manifest(self):
        with tempfile.TemporaryDirectory(prefix="native shaders ") as directory:
            root = Path(directory)
            script = root / "tools/native/build_runtime.sh"
            script.parent.mkdir(parents=True)
            shutil.copyfile(ROOT / "tools/native/build_runtime.sh", script)
            sources = {
                "port/runtime/gpu_compose.h": b"#define REGIONS 3\n",
                "port/host/compose.metal": b"// Current composition shader\n",
                "port/runtime/gpu3d_raster.h": b"#define STRIDE 64\n",
                "port/host/raster.metal": b"// Current raster shader\n",
            }
            for relative, payload in sources.items():
                path = root / relative
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(payload)
            shaders = root / "build/native/runtime"
            shaders.mkdir(parents=True)
            for name in ("compose", "raster"):
                (shaders / f"{name}_msl.h").write_text("stale\n")

            result = subprocess.run(["sh", script, "--shaders-only"], capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            preamble = b"#include <metal_stdlib>\nusing namespace metal;\n"
            for name, shared in (("compose", "gpu_compose"), ("raster", "gpu3d_raster")):
                with self.subTest(shader=name):
                    source = preamble + sources[f"port/runtime/{shared}.h"] + sources[f"port/host/{name}.metal"]
                    self.assertEqual((shaders / f"{name}.metal").read_bytes(), source)
                    header = (shaders / f"{name}_msl.h").read_text()
                    payload = header.split("{", 1)[1].split("}", 1)[0]
                    embedded = bytes(map(int, re.findall(r"\d+", payload)))
                    self.assertEqual(embedded, source + b"\0")
            self.assertFalse((root / "build/native/ffta2-native").exists())
