# If-conversion: which `if` arms become conditional instructions

mwccarm 2.0/sp1p5 (SHA-1 `6153c610734690650e563e03c5bbf45c9a060ee6`),
found in the Ghidra export (build/research/ghidra) and checked against
the compiler's own output on small test functions (2026-10-27).

## Where it happens

Backend control-flow driver 0x503c10, after register allocation, runs (at
-O2 and up) head/tail merging 0x503200, then the conditional optimization
0x503060 ("AFTER CONDITIONAL OPTIMIZATION"), then branch optimization to a
fixed point, head/tail merging again, and branch-to-epilogue 0x503700. The
conditional pass walks the basic blocks; for a block that ends in a
conditional branch it recognises an if/else diamond (0x5023a0) or an
if-then triangle (0x502310) and converts each arm on its own (0x5024e0
gives every instruction of the arm the branch's condition, or its
inverse).

## The rule

An arm is converted when:

- its instruction count (the block's count at +0x28) is at most 3 (0x502270);
  5 when optimizing for size (byte 0x63d6de: -O4,s or
  `#pragma optimize_for_size on`);
- or, for an arm whose block then leaves the function (the 0x502670
  case, which ends in a conditional return such as `bxeq lr` or
  `popne {.., pc}`), at most 4; 20 when optimizing for size;
- and every instruction can carry a condition (0x502460): its descriptor
  (table 0x5e774c, 0x1c bytes per opcode; the word at +0x18 becomes the
  pcode's +0x10) has bit 0x40000000, which every ARM data, load and store
  form has; and it has neither flag 0x200 (sets the flags: every S form,
  `cmp`/`cmn`/`tst`/`teq`, long multiplies, calls `bl`/`call`) nor 0x400
  (reads the flags: `adc`, `sbc`, `rsc`). A compare is allowed only when
  the instruction after it reads the flags. A branch ends the arm.

Head/tail merging runs first: statements both arms start or end with
move out of them, so an arm can come under the limit only after that.

Practical consequences for matching:

- The ROM runs an arm conditionally and ours branches: ours is longer than
  3 (4 before a return), or contains a call or a flag-setting operation
  (e.g. a `!= 0` test folded into `subs`). Shorten it, or make both arms
  share a first or last statement.
- Ours runs it conditionally and the ROM branches: the ROM's arm was
  longer or held a call or flag-setting op.
- A single same-condition run of 4-5 data instructions that does not end
  in a return means the unit was compiled optimizing for size. Over every
  ROM ARM function, ignoring `cmp`/`cmn` chains (`||` conditions), no
  such run exists outside hand-written asm (func_01ff8068): the two runs
  of 4 (func_0203dbc4, func_020adc48) both end in a conditional return.

## Checked on the compiler (-O4,p unless noted)

| Test | Arm | Result |
|---|---|---|
| three stores | 3 | `strne` x3 |
| four stores | 4 | branch; at -O4,s `strne` x4 |
| five stores | 5 | branch; at -O4,s `strne` x5 |
| call `g()` | call | branch (both modes) |
| `b = b - 1; if (b == 0) ..` | `subs` | branch (both modes) |
| if/else, 1 + 1 | 1, 1 | `addne`, `subeq` |
| if/else, 4 + 2 | 4, 2 | only the 2-instruction arm |
| `if (a) {4 stores; return;} 4 stores` | 4, then return | one arm `streq..`, `bxeq lr` |
| same with 5 + 5 | 5 | branch |
| `if (a) {..,p[2]=1;return;} ..,p[2]=2` | 3 + 3 after the shared first store moved out | both conditional |

## Pragmas

`opt_rebuildconditionals` and `opt_generateconditionalassignments` are
pragma names in the binary. `opt_generateconditionalassignments on` makes
the compiler fail with an internal error (ExpandIR.h line 92) on a plain
`if (v > 31) v = 31;`; `off` and `opt_rebuildconditionals` changed nothing
on the tests above.

## Tool

`match.py brief` (align.py `ifconv_note`) says when one side runs an arm
conditionally where the other branches, with the limits above. Over the
172 analysable unmatched drafts on 2026-10-27 it fires once
(func_ov011_021376b0): if-conversion is rarely what is left.

## Branch layout is rarely what is left either

Over the same 172 drafts, instructions only one side has that are
branches (excluding moved ones): 11 drafts have any, each 1-3 (`b`/`bcc`;
func_ov005_02135004, func_020fb4c4 the most). Loop and branch layout
(queue item 3: branch optimization 0x503340/0x5034b0, head/tail merge
0x503200, branch-to-epilogue 0x503700) therefore bears on few drafts.

