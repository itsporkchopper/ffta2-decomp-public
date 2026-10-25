"""Tiny readers for the few dsd-generated YAML values the tools need
(avoids a PyYAML dependency)."""
from __future__ import annotations
import re
from pathlib import Path


def scalar(path: Path, key: str) -> int:
    m = re.search(rf"^{key}:\s*(\S+)", Path(path).read_text(), re.M)
    if not m:
        raise KeyError(f"{key} not in {path}")
    return int(m.group(1), 0)


def overlay_base(path: Path, ov: int) -> int:
    text = Path(path).read_text()
    for block in re.split(r"\n  - ", text):
        if re.search(rf"^id:\s*{ov}\s*$", block.strip(), re.M) or block.strip().startswith(f"id: {ov}\n"):
            m = re.search(r"base_address:\s*(\d+)", block)
            if m:
                return int(m.group(1))
    raise KeyError(f"overlay {ov} not in {path}")
