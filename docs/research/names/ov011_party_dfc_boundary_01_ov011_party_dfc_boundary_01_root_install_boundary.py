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
PHASE = Path('build/research/names/naming-pass1/ov011_party_dfc_boundary_01')
MODULE = Path('config/usa/arm9/overlays/ov011')
SYMBOLS = MODULE/'symbols.txt'
BASE = '8976e4938bbe7c7ee7f314dcb65a1c79c265cf79'
GUARDED = ('config/usa/arm9', 'src', 'tools/renames.txt',
           'docs/research/names/verified-2026-11-23.tsv')
CONTRACT_SHA = 'b24150c192f3fd70111af4233e2d6def89934b9036c0ac893f0432bc69ec846a'
PREVIEW_SHA = '146ef006accc943f2c8bb26c884fb74a244dece10a10a8bfa9b864247203a145'
AUTHOR_SHA = '9191584770b1d4e769aed9ffee7dd671bdd974e9dee035c5c34382794d50537f'
REVIEW_SHA = '0413cb0f18eb8b93b68df3750d3f101a5fe16f7f40ea9f411c062c725635fa1a'
TABLE_SHA = 'ec711611a93fa4babeec1d0349cbdaab41df9077d01c6793d9931b96ea181869'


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
    contract = pinned(phase/'author_b1/boundary_contract.json', CONTRACT_SHA)
    preview = pinned(phase/'root_preview/receipt.json', PREVIEW_SHA)
    require(preview['head'] == BASE and preview['contract_sha256'] == CONTRACT_SHA,
            'Fixture does not certify this base and contract')
    require(preview['status'] == 'PASS_ISOLATED_INSTALLED_DSD_PREVIEW' and
            preview['production_writes'] == 0, 'Missing installed DSD evidence')
    require(sha((root/'tools/bin/dsd').read_bytes()) == preview['dsd_sha256'], 'DSD binary changed')
    target = root/SYMBOLS
    require(target.is_file() and not target.is_symlink(), 'Expected a regular symbol table')
    original = target.read_bytes()
    require(sha(original) == preview['input_symbols_sha256'], 'Current table differs from fixture')
    old = contract['old_row'].encode() + b'\n'
    tail = contract['anonymous_insert_row'].encode() + b'\n'
    require(original.endswith(old) and original.count(old) == 1, 'Unexpected final symbol row')
    tail_name, new_name = tail.split()[0], contract['proposed_name'].encode()
    arm9 = root/'config/usa/arm9'
    for table in arm9.rglob('symbols.txt'):
        for name in (tail_name, new_name):
            require(not re.search(rb'(?m)^'+re.escape(name)+rb'\s', table.read_bytes()),
                    f'Name occupied in {table}: {name!r}')
    require(b'addr:0x02143e00' not in original, 'OV011 boundary address already occupied')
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
    projected = original + tail
    require(sha(projected) == preview['projected_symbols_sha256'], 'Projected bytes differ from fixture')
    return target, original, projected, tail



def approve(root):
    phase = root/PHASE
    decision = pinned(phase/'independent_sdk/verdict.json', REVIEW_SHA)
    contract = pinned(phase/'author_b1/boundary_contract.json', CONTRACT_SHA)
    require(decision['status'] == 'PASS' and
            decision['decision'] == 'approve_exact_conditional_boundary' and
            decision['approved_aliases'] == 1 and decision['conditional_boundary'] is True and
            decision['ordinary_whole36_alias_approved'] is False and not decision['blockers'],
            'Expected the independently approved bounded alias')
    pins = {
        'author_metadata': ('author_b1/final_metadata.json', AUTHOR_SHA),
        'boundary_contract': ('author_b1/boundary_contract.json', CONTRACT_SHA),
        'Root_preview': ('root_preview/receipt.json', PREVIEW_SHA),
        'reviewed_table': ('independent_sdk/reviewed.tsv', TABLE_SHA),
    }
    for key, (relative, expected) in pins.items():
        evidence = decision[key]
        raw = (phase/relative).read_bytes()
        require(evidence['path'] == str(PHASE/relative) and
                evidence['sha256'] == expected == sha(raw) and evidence['bytes'] == len(raw),
                f'Independent approval has a different {key}')
    start, end = contract['proved_span']
    tail_start, tail_end = contract['anonymous_tail']
    require(decision['semantic_alias'] == {
        'old': contract['old_symbol'], 'new':contract['proposed_name'], 'module':'ov011',
        'kind':'bss', 'start':start, 'end':end, 'proved_bytes':4,
    }, 'Reviewed alias or boundary changed')
    require(decision['required_anonymous_boundary'] == {
        'name':'data_ov011_02143e00', 'start':tail_start, 'end':tail_end, 'bytes':32,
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
