/* I/O accesses the rewrite did not route (a register reached through a
 * pointer variable, CTRDGi_ChangeLatestAccessCycle's `u16 *p = 0x4000204`):
 * the I/O range of the window is inaccessible, so such an access faults;
 * the handler decodes the faulting arm64 load or store, performs it on the
 * register model (khdays_io_load/store), updates the destination register
 * (or the base, for pre/post-index forms) and continues after it. Each
 * faulting instruction is reported once (IO_GUARD_QUIET=1 silences it).
 * khdays-port's io_guard.c only reported these and stopped. */
#include "io_guard.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/ucontext.h>

#include "khdays_references.h"
#include "window.h"

#define MAX_SEEN 256
static unsigned long long seen[MAX_SEEN];
static int nseen, quiet = -1;

static unsigned long long *reg(ucontext_t *uc, unsigned int n)
{
    static unsigned long long zero;
    if (n == 31) {
        zero = 0;
        return &zero; /* xzr (never sp in these encodings' Rt) */
    }
    if (n == 29)
        return (unsigned long long *)&uc->uc_mcontext->__ss.__fp;
    if (n == 30)
        return (unsigned long long *)&uc->uc_mcontext->__ss.__lr;
    return (unsigned long long *)&uc->uc_mcontext->__ss.__x[n];
}

static unsigned long long *base_reg(ucontext_t *uc, unsigned int n)
{
    return n == 31 ? (unsigned long long *)&uc->uc_mcontext->__ss.__sp : reg(uc, n);
}

int io_guard_handle(void *fault_address, void *context)
{
    ucontext_t *uc = context;
    unsigned char *a = fault_address;
    if (a < khdays_window || a >= khdays_window + WINDOW_SIZE)
        return 0;
    khdays_ref ds = (khdays_ref)(a - khdays_window);
    if (ds - 0x04000000u >= 0x01000000u)
        return 0;
    unsigned long long pc = uc->uc_mcontext->__ss.__pc;
    unsigned int insn = *(const unsigned int *)pc;
    unsigned int size = 1u << (insn >> 30), opc = (insn >> 22) & 3, rt = insn & 31, rn = (insn >> 5) & 31;
    int writeback = 0;
    long long imm = 0;
    if ((insn & 0x3b000000u) == 0x39000000u) {
        /* load/store register, unsigned immediate */
    } else if ((insn & 0x3b200000u) == 0x38000000u) {
        unsigned int mode = (insn >> 10) & 3; /* 0 unscaled, 1 post, 3 pre, 2 unprivileged */
        imm = (long long)((int)(insn << 11) >> 23); /* imm9, sign-extended */
        writeback = mode == 1 || mode == 3;
    } else if ((insn & 0x3b200c00u) == 0x38200800u) {
        /* register offset */
    } else {
        fprintf(stderr, "io_guard: instruction 0x%08x at 0x%llx reaches DS 0x%08x: not decoded\n", insn, pc, ds);
        return 0;
    }
    if (insn & (1u << 26)) /* SIMD&FP register: not a register access the game makes */
        return 0;
    if (quiet < 0)
        quiet = getenv("IO_GUARD_QUIET") != 0;
    int known = 0;
    for (int i = 0; i < nseen; i++)
        known |= seen[i] == pc;
    if (!known && nseen < MAX_SEEN) {
        seen[nseen++] = pc;
        if (!quiet)
            fprintf(stderr, "io_guard: %s of %u bytes at DS 0x%08x from pc 0x%llx (not routed by the rewrite)\n",
                    opc == 0 ? "store" : "load", size, ds, pc);
    }
    if (size == 8) {
        if (opc == 0) {
            khdays_vstore32(ds, (unsigned int)*reg(uc, rt));
            khdays_vstore32(ds + 4, (unsigned int)(*reg(uc, rt) >> 32));
        } else {
            *reg(uc, rt) = (unsigned long long)khdays_vload32(ds) | (unsigned long long)khdays_vload32(ds + 4) << 32;
        }
    } else if (opc == 0) {
        unsigned int v = (unsigned int)*reg(uc, rt);
        if (size == 1) khdays_vstore8(ds, v); else if (size == 2) khdays_vstore16(ds, v); else khdays_vstore32(ds, v);
    } else {
        unsigned int v = size == 1 ? khdays_vload8(ds) : size == 2 ? khdays_vload16(ds) : khdays_vload32(ds);
        unsigned long long x = v;
        if (opc >= 2) { /* signed: to 64 bits (opc 2) or 32 (opc 3) */
            long long sv = size == 1 ? (signed char)v : size == 2 ? (short)v : (int)v;
            x = opc == 2 ? (unsigned long long)sv : (unsigned long long)(unsigned int)sv;
        }
        if (rt != 31)
            *reg(uc, rt) = x;
    }
    if (writeback)
        *base_reg(uc, rn) += (unsigned long long)imm;
    uc->uc_mcontext->__ss.__pc = pc + 4;
    return 1;
}
