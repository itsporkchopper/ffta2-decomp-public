# Which compiler options the game region was built with

Sweeps over the matched drafts, 2026-10-29 (rnd; main 7ca6a655 to
8673f6ac). Each prepends one pragma to a matched draft that contains a loop
(`goto`, `for`, `while` or `do`) and scores it; a draft "still matches" at
score 0. Region: SDK is main below 0x02020000, game is main from
0x02020000 plus the overlays; pikmin later placed the main boundary at
0x0201d9d0, which moves 23 rotation-tested drafts (all still matching)
into game; only the rotation row is recounted (mwccarm-rnd, rnd). (pikmin's ROM survey: game loops are almost all
entered with `b cond` and tested at the bottom, unrotated; SDK loops are
mostly rotated, with the test copied before the body).

| Pragma prepended | Game goto drafts | Game drafts without goto | SDK drafts |
|---|---|---|---|
| `opt_rotateloops off` | 1717 / 1717 | 142 / 151 | 145 / 206 |
| same, boundary 0x0201d9d0 (itcm as SDK) | 1731 / 1731 | 151 / 160 | 122 / 183 |
| `optimization_level 2` | 1529 / 1717 | 138 / 151 | not run |
| `optimize_for_size on` | 815 / 1717 | 105 / 151 | not run |
| `optimization_level 3` + `opt_rotateloops off` | 1671 / 1717 | not run | not run |

Level 3 + rotation off (2026-10-30, main 7325fe97, both pragmas before the
draft's own; lane 15's test, pikmin): level 3 differs from -O4 only by the
single IR pass and the address-mode retries, so the 46 breaks are game
functions where level 4's extras act. Control: `optimization_level 4` +
rotation off in the same place breaks none of the 46. By region: 39 main,
2 ov000, 2 ov011, 1 each ov003/ov004/ov005; scores 4 to 204 (lowest:
func_02023be0, func_020ada44, func_020d6478, func_020ddc10,
func_ov005_02134e30 at 4). The level-2 row also has the level first.

Rotation off changes nothing in game code except nine drafts whose loops
the ROM does rotate, clustered in a few files: func_020415a0,
func_02041624, func_0204164c, func_020416a4, func_ov007_021378ac,
func_ov013_021360a0, func_ov013_02136a30, func_ov013_02136ac0,
func_ov013_021374d8. Level 2 and size optimization each break many drafts,
so neither is the game's setting; a build with loop rotation off fits.
No mwccarm build (1.2, 2.0 base to sp2p4, DSi) lacks rotation or defaults
it off (pikmin), so it came from a pragma option, prefix header or
per-file pragmas. The rotated main functions are one linked-list module
(0x020415a0-0x020416c4); the ov013 ones are NitroSDK WM code in ov013's
tail (from 0x02135db0); func_ov007_021378ac's loop is a compiler struct
copy (try a struct assignment).

Rewrites: six matched game goto loops written as plain `for`/`while`
(func_0201f590, func_02036a84, func_02048528, func_ov004_02133704,
func_02048978, func_0204ab94) score 11, 5, 6, 2, 6 and 4 at the default
options and 0 under `#pragma opt_rotateloops off` (also 0 under
`optimization_level 2`). The goto spelling was a workaround for rotation.

Unmatched drafts: neither `opt_rotateloops off` nor
`opt_optimizenonregaccess off` alone improved any of the 108; search.py's
pragma mode tries both. `optimization_level 2` matched func_0204f6c0 (see
mwcc-regalloc.md, 'Loop counters copied by CSE'). What each option does:
pikmin's write-up, `docs/research/mwccarm-optimization-level.md`.

## Other option signatures

The [non-level option inventory](mwccarm-option-signatures.md) records the
reviewed native gates, source opportunities and limits for the other optimizer,
code-generation and ABI settings. It also separates the historical matrix
cohorts and score semantics. No additional SDK-versus-game setting is
established there; a code shape or an unchanged draft alone does not identify
the original flag.

## Aligned externs in the SDK region

pikmin (lane 27) traced unrotated loops in the rotated SDK region to
functions the compiler's IR optimizer skips because they name an object
declared `__attribute__((aligned(N)))` (`mwccarm-optimization-level.md`,
'Functions IRO skips'). Checked on matched drafts (rnd, 2026-10-30, main
2e755563), each goto loop rewritten as a plain `for`/`while`:

| Function | Plain loop | Plus the aligned(32) extern |
|---|---|---|
| func_02009e18 (`data_0211f060`) | 13 | 0, also without its `opt_strength_reduction off` |
| func_020102e4 (`data_02121160` or `data_02121140`) | 14 | 0 with either; 10 without the `volatile` read |
| func_0200a0bc (`data_0211f060`) | 0 | 0 (its loop does not rotate) |

So these SDK functions were plain loops over aligned buffers. Which of
func_020102e4's two objects is aligned is not determined. No unmatched game
function shows this sign (lane 27).

## SDK and itcm at level 3

`#pragma optimization_level 3` placed before each draft's own pragmas, over
every matched SDK draft (main below 0x0201d9d0: 758) and itcm draft (56)
(rnd, 2026-10-30, main d990e407; pikmin lane 29's test): 793 still match,
21 break (20 SDK, 1 itcm: func_01ffa5b4). The six pikmin predicted from
neutral fixtures all break: func_02002da0 50, func_02003124 9,
func_0201ce30 17, func_02001500 8, func_02001d18 8, func_02000c9c 7.
Others: func_02017128 2, func_0200667c 4, func_020078c0 4, func_02012928 4,
func_02012f28 4, func_0201a6d0 4, func_020123e0 12, func_02004ab8 14,
func_0201262c 42, func_02000ff0 57, func_020016b8 57, func_02001a44 111,
func_020012e0 174, func_020021a8 384. So the SDK was built at level 4 (the
`-O4` the project uses), with loop rotation on; itcm's one break is in its
game-like part (from 0x01ff92cc, pikmin).
