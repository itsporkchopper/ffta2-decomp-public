"""Install only the isolated, independently approved OV011 BSS boundary."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

NAMING = Path('/Users/jocole/misc-repos/ffta2-decomp-naming').resolve()
PHASE = Path('build/research/names/naming-pass1/ov011_party_ccc_coverage_01')
MODULE = Path('config/usa/arm9/overlays/ov011')
SYMBOLS = MODULE/'symbols.txt'
BASE = 'a14bc54714a7a7de137944498093aa61734d4019'
GUARDED = ('config/usa/arm9', 'src', 'tools/renames.txt',
           'docs/research/names/verified-2026-11-23.tsv')
CONTRACT_SHA = '92a1f458b989b852d214ca56d543242036d084f46dc5ba3afa50e64823a56d87'
PREVIEW_SHA = '100137a9ed2cb1ead7dfb90e946ef9c92e3c95daaccb23f9b6f9e1d7c6b5840b'
AUTHOR_SHA = 'ad389a3cc220a6447209dd0ef203f61025ae022b41f2e8555a43310149771cd1'
REVIEW_SHA = 'f8fb9d1caf5ff2425839d542602da1224904dcc1e32e04461747a1d00d6113b0'
TABLE_SHA = '9a5cb40e71da850db27dbf137fa9bf7c5ff26c2bea085babf73b6c321dcc526d'


def require(condition, message):
    if not condition:
        raise SystemExit(message)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes()
    require(sha(raw) == expected, f'Input changed: {path}')
    return json.loads(raw)


def current(root):
    def git(*args):
        return subprocess.check_output(['git', '-C', str(root), *args])

    head = git('rev-parse', 'HEAD').decode().strip()
    require(git('branch', '--show-current').strip() == b'agent/naming', 'Expected agent/naming')
    require(not git('status', '--porcelain', '-z'), 'Expected a clean naming worktree')
    require(not git('diff', '--name-only', BASE, '--', *GUARDED), 'Inputs changed since preview')
    return head


def project(root):
    phase = root/PHASE
    contract = pinned(phase/'prefix_author/boundary_contract.json', CONTRACT_SHA)
    preview = pinned(phase/'root_layout_fixture_post_dfc/receipt.json', PREVIEW_SHA)
    require(preview['head'] == BASE and preview['base'] == BASE,
            'Fixture does not certify this base and contract')
    require(preview['status'] == 'PASS_ISOLATED_LAYOUT_ONLY' and
            preview['production_writes'] == 0, 'Missing installed DSD evidence')
    require(sha((root/'tools/bin/dsd').read_bytes()) == preview['dsd_sha256'], 'DSD binary changed')
    target = root/SYMBOLS
    require(target.is_file() and not target.is_symlink(), 'Expected a regular symbol table')
    original = target.read_bytes()
    require(sha(original) == preview['input_symbols_sha256'], 'Current table differs from fixture')
    old = contract['old_row'].encode() + b'\n'
    tail = contract['anonymous_insert_row'].encode() + b'\n'
    successor = contract['exact_successor']
    next_row = f"{successor['name']} kind:bss addr:{successor['address']}\n".encode()
    require(original.count(old + next_row) == 1, 'Unexpected adjacent symbol rows')
    tail_name, new_name = tail.split()[0], contract['proposed_name'].encode()
    arm9 = root/'config/usa/arm9'
    for table in arm9.rglob('symbols.txt'):
        for name in (tail_name, new_name):
            require(not re.search(rb'(?m)^'+re.escape(name)+rb'\s', table.read_bytes()),
                    f'Name occupied in {table}: {name!r}')
    require(b'addr:0x02143de8' not in original, 'OV011 boundary address already occupied')
    require(re.search(rb'(?m)^\s*\.bss\s+start:0x02143ca0 end:0x02143e20 kind:bss align:32$',
                      (root/MODULE/'delinks.txt').read_bytes()), 'OV011 BSS geometry changed')
    tail_lo, tail_hi = contract['anonymous_tail']
    qualified = []
    for relocs in sorted(arm9.rglob('relocs.txt')):
        for address, modules in re.findall(rb'to:0x([0-9a-fA-F]+) module:overlays?\(([^)]*)\)',
                                           relocs.read_bytes()):
            if b'11' in modules.split(b',') and tail_lo <= int(address, 16) < tail_hi:
                qualified.append((str(relocs), address))
    require(not qualified, f'Interior OV011 relocation targets: {qualified}')
    projected = original.replace(old + next_row, old + tail + next_row, 1)
    require(sha(original) == contract['current_symbols']['sha256'] and
            sha(projected) == contract['after_boundary']['sha256'], 'Contract table hashes differ')
    require(sha(projected) == preview['projected_symbols_sha256'], 'Projected bytes differ from fixture')
    return target, original, projected, tail



def approve(root):
    phase = root/PHASE
    decision = pinned(phase/'prefix_independent_sdk/verdict.json', REVIEW_SHA)
    contract = pinned(phase/'prefix_author/boundary_contract.json', CONTRACT_SHA)
    require(decision['status'] == 'PASS' and
            decision['decision'] == 'approve_exact_conditional_284_prefix_alias' and
            decision['whole_300_alias_approved'] is False and
            decision['whole_16_tail_alias_approved'] is False and
            decision['production_application_performed'] is False and not decision['blockers'],
            'Expected only the independently approved bounded alias')
    pins = {
        'author': ('prefix_author/final_metadata.json', AUTHOR_SHA),
        'contract': ('prefix_author/boundary_contract.json', CONTRACT_SHA),
        'fixture': ('root_layout_fixture_post_dfc/receipt.json', PREVIEW_SHA),
        'table': ('prefix_independent_sdk/reviewed.tsv', TABLE_SHA),
    }
    for key, (relative, expected) in pins.items():
        evidence = decision[key]
        raw = (phase/relative).read_bytes()
        require(evidence['path'] == str(PHASE/relative) and
                evidence['sha256'] == expected == sha(raw) and evidence['bytes'] == len(raw),
                f'Independent approval has a different {key}')
    start, end = contract['proved_span']
    tail_start, tail_end = contract['anonymous_tail']
    alias = {key: value for key,value in decision['semantic_alias'].items() if key != 'role'}
    require(alias == {
        'old':contract['old_symbol'], 'new':contract['proposed_name'], 'module':'ov011',
        'kind':'bss', 'start':start, 'end':end, 'bytes':284,
    }, 'Reviewed alias or boundary changed')
    tail = {key: value for key,value in decision['required_anonymous_boundary'].items()
            if key != 'whole_tail_role'}
    require(tail == {
        'name':'data_ov011_02143de8', 'module':'ov011', 'start':tail_start, 'end':tail_end, 'bytes':16,
        'exact_row':contract['anonymous_insert_row'],
    }, 'Reviewed anonymous tail changed')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--apply', action='store_true')
    args = parser.parse_args()
    root = args.root.resolve(strict=True)
    require(root == NAMING, 'Pass the explicit isolated naming worktree as --root')
    head = current(root)
    target, original, projected, tail = project(root)
    approve(root)
    if args.apply:
        require(current(root) == head, 'Checkout changed during preflight')
        with tempfile.NamedTemporaryFile(dir=target.parent, prefix='.symbols.', delete=False) as stream:
            temporary = Path(stream.name)
            stream.write(projected)
        try:
            os.chmod(temporary, target.stat().st_mode & 0o777)
            require(not target.is_symlink() and target.read_bytes() == original, 'Symbol table changed')
            os.replace(temporary, target)
        finally:
            temporary.unlink(missing_ok=True)
    print(json.dumps({
        'status': 'APPLIED' if args.apply else 'PREVIEW', 'head': head, 'base': BASE,
        'before_sha256': sha(original), 'after_sha256': sha(projected),
        'inserted': tail.decode().strip(), 'independent_review_sha256': REVIEW_SHA,
    }, indent=2))


if __name__ == '__main__':
    main()
