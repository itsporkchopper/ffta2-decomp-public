"""Validate and install the reviewed CharaMake anonymous BSS boundary once."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

NAMING = Path('/Users/jocole/misc-repos/ffta2-decomp-naming').resolve()
PHASE = Path('build/research/names/naming-pass1/ov012_charamake_bss_01')
BASE = 'd1591a352c7f64fccb17d0a5cd04795971b1e632'
HEAD = 'b038898a170c145d07219c10e12b35cebab202ca'
SYMBOLS = Path('config/usa/arm9/overlays/ov012/symbols.txt')
GUARDED = ('config/usa/arm9', 'src', 'tools/renames.txt',
           'docs/research/names/verified-2026-11-23.tsv')


def require(condition, message):
    if not condition:
        raise SystemExit(message)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes()
    require(sha(raw) == expected, f'Input changed: {path}')
    return json.loads(raw)


def unchanged(root):
    def git(*args):
        return subprocess.check_output(['git', '-C', str(root), *args])

    require(git('rev-parse', 'HEAD').decode().strip() == HEAD, 'Unexpected naming HEAD')
    require(not git('status', '--porcelain', '-z'), 'Unexpected worktree changes')
    require(not git('diff', '--name-only', BASE, '--', *GUARDED), 'Sources, configuration or ledger changed')


def project(root):
    unchanged(root)
    phase = root/PHASE
    contract = pinned(phase/'author/boundary_contract.json',
                      '5d79d9dac8b8c1c0df24e86f7d00bd1f9a465717af34d4ddc06aedd3696b1885')
    preview = pinned(phase/'root_preview/receipt.json',
                     'f296f92806e29ee390dfd28898b8072389079aedab60ae8e952bbfebe0fa4d6e')
    peer = pinned(phase/'independent_review8/verdict.json',
                  '96117c1f1c7a2fcd06b8f2c4583f5c437a6f6da2a4ced6dfc2ed5cf265702604')
    require(peer['status'] == 'PASS_CONDITIONAL_PLAN_ONLY' and preview['head'] == BASE,
            'Wrong review or preview stage')
    target = root/SYMBOLS
    require(target.is_file() and not target.is_symlink(), 'Expected a regular symbol table')
    original = target.read_bytes()
    lines = original.splitlines(keepends=True)
    old, tail, successor = [line.encode()+b'\n' for line in contract['expected_post_boundary_rows']]
    require(sha(original) == preview['input_symbols_sha256'], 'Current table differs from preview')
    require(lines.count(old) == lines.count(successor) == 1 and
            lines.index(successor) == lines.index(old)+1, 'Unexpected predecessor/successor')
    require(b'addr:0x021375c4' not in original, 'Boundary address occupied in OV012')
    name = tail.split()[0]
    for table in (root/'config/usa/arm9').rglob('symbols.txt'):
        require(not re.search(rb'(?m)^'+re.escape(name)+rb'\s', table.read_bytes()),
                f'Boundary name occupied: {table}')
    tail_targets = []
    for relocations in (root/'config/usa/arm9').rglob('relocs.txt'):
        for address, modules in re.findall(rb'to:0x([0-9a-fA-F]+) module:overlays?\(([^)]*)\)', relocations.read_bytes()):
            if b'12' in modules.split(b',') and 0x021375c4 <= int(address,16) < 0x021375c8:
                tail_targets.append((str(relocations),address))
    require(not tail_targets, f'Anonymous tail has relocation targets: {tail_targets}')
    projected = original.replace(old,old+tail,1)
    require(projected.replace(tail,b'',1) == original and sha(projected) == preview['projected_symbols_sha256'],
            'Insertion differs from verified DSD input')
    return target, original, projected, tail


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--apply', action='store_true')
    args = parser.parse_args()
    root = args.root.resolve(strict=True)
    require(root == NAMING, 'Pass the explicit isolated naming worktree as --root')
    target, original, projected, tail = project(root)
    if args.apply:
        unchanged(root)
        with tempfile.NamedTemporaryFile(dir=target.parent,prefix='.symbols.',delete=False) as stream:
            temporary = Path(stream.name)
            stream.write(projected)
        try:
            os.chmod(temporary,target.stat().st_mode & 0o777)
            require(not target.is_symlink() and target.read_bytes() == original,
                    'Symbol table changed during preflight')
            os.replace(temporary,target)
        finally:
            temporary.unlink(missing_ok=True)
    print(json.dumps({'status':'APPLIED' if args.apply else 'PREVIEW','head':HEAD,
        'before_sha256':sha(original),'after_sha256':sha(projected),'inserted':tail.decode().strip()},indent=2))


if __name__ == '__main__':
    main()
