"""regflow.py on synthetic ROM assembly: base write-back, second-register
writes, joins, a conditional early exit and a jump table. Stdlib only:
    python3 tools/native/tests/test_regflow.py
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import regflow  # noqa: E402

U = regflow.UNKNOWN
ENTRY = {r: ("entry", r) for r in range(4)}
failures = []


def check(name, got, want):
    if got != want:
        failures.append("%s: got %r, want %r" % (name, got, want))


def at_call(body):
    """provenance() at the first `bl Callee` of a synthetic function."""
    regflow.asm = lambda caller: ["arm_func_start F", "F:"] + body + ["arm_func_end F"]
    return regflow.provenance("F", "Callee", 1)


# one instruction
for line, written in [
        ("str r0, [r1], #4", {1}), ("str r0, [r1, #4]!", {1}),
        ("ldr r0, [r1], #4", {0, 1}), ("ldr r2, [r1, #4]!", {1, 2}),
        ("ldmia r1!, {r2, r3}", {1, 2, 3}), ("stmia r1!, {r2, r3}", {1}),
        ("umull r0, r1, r2, r3", {0, 1}), ("smlal r2, r3, r0, r1", {2, 3}),
        ("ldrd r2, [r0]", {2, 3}), ("str r0, [r1, #4]", set()),
        ("ldr r0, [r2, r3]", {0})]:
    s = regflow.step(ENTRY, line, {})
    check(line, {r for r in range(4) if s[r] == U}, written)

check("deref load", regflow.step(ENTRY, "ldr r0, [r1, #4]", {})[0], ("deref", 1, 4))

# a store invalidates a global word loaded earlier
s = regflow.step(ENTRY, "ldr r1, .L1", {".L1": "gX"})
s = regflow.step(s, "ldr r2, [r1, #8]", {})
check("global load", s[2], ("global", "gX", 8))
check("store kills global", regflow.step(s, "str r0, [r3]", {})[2], U)

# a conditional move joins with the state before it
p = at_call(["cmp r0, #0", "moveq r1, #5", "bl Callee", "bx lr"])
check("cond join r1", p[1], U)
check("cond join r0", p[0], ("entry", 0))

# a conditional early return: the move on the leaving path never reaches the call
p = at_call(["cmp r0, #0", "moveq r1, #5", "bxeq lr", "bl Callee", "bx lr"])
check("early exit", p[1], ("entry", 1))

# a constant set on both arms of a branch survives the join
p = at_call(["cmp r0, #0", "bne .Lb", "mov r1, #7", "b .Lc", ".Lb:", "mov r1, #7", ".Lc:", "bl Callee", "bx lr"])
check("both arms", p[1], ("const", 7))

# a jump table: each case is a successor, so different constants join to unknown
p = at_call(["cmp r0, #2", "addls pc, pc, r0, lsl #2", "b .Ld", "b .L0", "b .L1", "b .L2",
             ".L0:", "mov r1, #1", "b .Ld", ".L1:", "mov r1, #1", "b .Ld", ".L2:", "mov r1, #2",
             ".Ld:", "bl Callee", "bx lr"])
check("jump table", p[1], U)

# write-back of the argument register before the call
p = at_call(["ldr r3, [r1], #4", "bl Callee", "bx lr"])
check("post-index base", p[1], U)
check("post-index dest", p[3], U)

# a word loaded through an incoming register, past an unrelated move and an early exit
p = at_call(["push {r4, r10, lr}", "mov r10, r0", "ldr r0, [r10, #0x0]", "mov r6, #0x0", "cmp r0, #0x0",
             "moveq r0, #0x1", "popeq {r4, r10, pc}", "bl Callee", "pop {r4, r10, pc}"])
check("deref", p[0], ("deref", 0, 0))

# a call between the load and its use: the callee may change the word
p = at_call(["mov r4, r0", "ldr r5, [r4, #8]", "bl Other", "mov r0, r5", "bl Callee", "bx lr"])
check("deref across a call", p[0], U)

if failures:
    print("\n".join(failures))
    sys.exit(1)
print("regflow: all cases pass")
