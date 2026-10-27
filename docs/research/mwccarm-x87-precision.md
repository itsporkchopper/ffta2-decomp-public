# Host x87 precision explains the formatter switch

2026-10-26, mwccarm-rnd. Original sp1p5 SHA-1:
`6153c610734690650e563e03c5bbf45c9a060ee6`.

The natural flat-switch version of func_0201368c matches the ROM when the
original compiler starts with x87 precision control set to 53 bits. Before
the approved rollout, the shared launcher started at 64 bits and built the wrong jump table.
The compiler executable, flags, case values and source are the same in both
experiments. This resolves the dispatch question in the matching guide.

The user-approved rollout at `af9b7f3` now makes 53 bits the shared default
and registers the natural formatter. `WIBO_X87_PRECISION=64` is an experiment
override. Compile-cache and search-history keys include the mode. The results
below preserve the original investigation; the later decision-site audit is
in [mwccarm-x87-decisions.md](mwccarm-x87-decisions.md).

## Measured result

| original compiler launched through | observed control word | ROM score | function size |
|---|---|---:|---:|
| shared wibo before adoption | 0x037f (64-bit precision) | 14 | 0x820 |
| separate research wibo, option unset | 0x037f | 14 | 0x820 |
| separate research wibo, precision=53 | 0x027f | 0 / MATCH | 0x824 |

The unset research launcher produced complete ELF objects identical to the
then-shared launcher on both the formatter and a small classifier. A neutral
observer produces identical objects too, while recording the control word
and actual group boundaries. A second experiment changes precision only
around the switch-grouping call and restores it afterwards: it produces the
same matching result. This isolates switch grouping as the formatter's cause.

The conversion selector is a byte, proved by the consumer's `ldrb` and its
matched producer func_02011e50. An independent dispatch interpreter checks
all 256 values, including the 255 error sentinel, against the ROM and both
precision variants. All agree on the semantic conversion handler. Arbitrary
signed-int selectors are outside that proof.

## Why the table changes

The ARM switch grouping function is 0x585b90; its only observed caller site
is 0x500115. It sorts explicit case labels, forms groups, then 0x585a30
emits the median group recursively. Entry 0x5990f0 uses a jump table for a
group containing at least four explicit cases, otherwise comparisons.

The density loop at 0x585cf0 compares an x87 quotient directly against a
stored binary64 `0.4` at 0x5f2470. There is no intervening store that rounds
the quotient to binary64. That constant is slightly above exact 2/5:

```
binary64(0.4) - 2/5 = 1/45035996273704960
```

At 64-bit precision, a ratio such as 12/30 stays below the stored threshold;
at 53-bit precision it rounds to the same value as the threshold and passes.
This changes the formatter's d..o group into d..u, exactly as in the ROM.
The other table remains A..G, and the conversion bodies already matched.

The grouping algorithm also indexes a raw case value with group_count-1,
rather than the previous group's start. This is confirmed in disassembly
and retained in the private model. A conventional density clustering model
would predict different results even with the right precision.

A small-input model predicts all 31 original-compiler table-bound tests,
including exact/below/above density thresholds and two dense clusters.
It does not cover arbitrary 32-bit overflow, unsigned ordering or Thumb reach.
Readable compiler reconstructions and the model remain in the local-only
`~/misc-repos/mwccarm-decomp` repository.

The read-only PPC reference's README also documents Windows starting at
53-bit precision versus wibo at 64. That corroborates the historical
environment explanation; the original game's Windows build was not observed.

## Research launcher and invocation

Separate binary, built from wibo 1.2.0 with the existing TLS fast path:

```
build/research/mwccarm-rnd/switch-case/wibo53
```

Enable it with `WIBO_X87_PRECISION=53` before invoking the original compiler.
The patch changes precision-control bits immediately before the guest PE
entry, preserving the other control bits. Unset leaves the state unchanged;
invalid values exit 2 with an explanatory message.

The research check wrapper selects that launcher and rejects registration:

```
/usr/bin/python3 build/research/mwccarm-rnd/switch-case/run_match.py check func_0201368c build/research/mwccarm-rnd/switch-case/full_flat.c
```

It prints `MATCH func_0201368c (0x824 bytes)`. This is a research launch
result from the original investigation. The coordinator subsequently
completed compatibility checks and the approved rollout described above.

Research launcher SHA-256:
`48ac101804bbdce8d8515afeb9f86a59dfd8f00f71dfb1b16181524440311092`.
Pre-adoption shared launcher SHA-256:
`1b58c1d73f1f9a4734a665bac18e5e26c8a37fb2463331f9d2a83cb3b19303f4`.

Durable local files under `mwccarm-decomp/tests/switch-case/` include the
startup patch, build script, same-path controls, control-word logs and check
wrapper. Test outputs live in the shared research scratch directory. The
startup test serializes its output writes to avoid simultaneous probe races.

## Effects outside switches

Startup precision also changes original-compiler constant folding:

| expression | CW64 result bits | CW53 result bits |
|---|---|---|
| `(double)0x8000000000000401ULL` | 43e0000000000001 | 43e0000000000000 |
| `(double)0x4000000000000201LL` | 43d0000000000001 | 43d0000000000000 |

The integer64 conversion helper 0x4d30f0 builds the value through repeated
doubling and bit addition in an x87 register. Earlier rounding changes the
eventual double by one ULP in these probes. An exactly representable control
is unchanged. The same-path stock and research-unset objects are identical;
the research-53 object differs in the predicted return words.

The bounded original-binary audit identifies 16 enclosing ranges with x87
comparisons, including switch density, spill selection, aggregate-assignment
candidate profitability, text-encoding detection and constant comparisons /
conversions. A scan of comparison instructions is not an exhaustive audit of
floating-point arithmetic effects. Private notes classify each site and its
evidence separately.

The allocator's direct ratio ordering has a bounded numerical argument for
stored signed32 costs divided by positive signed16 degrees. That does not
establish that earlier cost construction or the whole allocator is unchanged.
Aggregate candidate ordering uses a binary64 0.1 threshold. Later original-
helper controls confirm an ordering-sign flip for constructed records; source
builder reachability and applied-IR impact remain unproven. See the later audit.

## Verification and full-ROM compatibility

Parent reruns under Python 3.9 confirmed the 31 table predictions, the
scoped-precision experiment, startup state and ELF controls, exact formatter
MATCH, byte-domain dispatch checks and global constant-folding discriminators.
Original compiler and shared launcher hashes remained unchanged during those probes.

The coordinator built the registered corpus twice at pinned commit
`27a468d71770a5e00e1de877fb0a23d35c2e5b9e`. Both saved ROMs independently hash
to the original SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`.
The stock control used the existing compile cache, including at least one
verified cache hit. The precision-53 build bypassed that cache. This was not
a pair of entirely uncached builds.

An independent, stricter comparison enumerates the actual source-object
directories and requires identical sets of exactly **7,246 objects** per side.
It applies only GNU `objcopy --strip-debug` to separate copies, then compares
the entire normalized ELF bytes. All 7,246 pairs are identical. This includes
retained non-debug relocation targets, symbols, NOBITS/BSS sizes, alignments
and section metadata. Original input bytes are checked again after each pair.

The comparator detects the known formatter difference, an isolated non-code
relocation-target difference with identical raw section contents, and a BSS
size change. Missing inputs, malformed objects, subprocess errors, differing
object sets and incorrect counts abort rather than count as equal.
Complete per-object hashes and controls are retained privately under
`mwccarm-decomp/tests/x87-corpus/`; normalized copies remain in research scratch.

Coordinator evidence is in `build/research/x87/` (per-mode commit, build log,
status and summary files). Strict comparison evidence is in
`build/research/mwccarm-rnd/x87-corpus/`. The result establishes compatibility
for this pinned registered corpus. The constant-folding discriminators above
show that precision can change other inputs; it is not universal neutrality.
The shared 53-bit default was subsequently approved and adopted; these fixed-
corpus limits remain in force.

Coordinator update at 20:37: all 80 current unmatched drafts containing a
switch score identically in both modes. The formatter's then-current explicit
dispatch workaround remains score 8 in both; the natural flat source is
the source that changes from 14 to MATCH. The later full-ROM comparison and
strict normalized-object comparison passed as recorded above.

The mode must be isolated in experiments. `tools/cc_cache.py` omits environment
variables from its key, and search history also omits the precision mode.
The same research launcher with the option unset or set therefore has the
same compile-cache identity despite producing different objects. Changing an
environment variable alone also does not dirty Ninja outputs. The precision-53
build used `FFTA2_NO_CC_CACHE=1` at configure time and a separate build to avoid
those confounders. `--no-history` isolates search history but does not select the
research launcher; public tools still use their configured shared launcher.
