/* Register-allocation dump hook for mwccarm 2.0/sp1p5 (tools/xray.py).
 *
 * Built for i386 Windows with clang and injected into a copy of
 * mwccarm.exe as a new section; xray.py redirects three calls in
 * colorinstructions (0x513ca0) here:
 *   call buildinterferencegraph(proc)  ->  xray_build(proc)
 *   call colorgraph(simplifygraph())   ->  xray_color(pushed)
 *   call insertspillcode()             ->  xray_spill()
 * and three in the CodeGen pipeline (0x471d6d, after the FINAL CODE point;
 * 0x471afa and 0x471bed, the coalescing driver):
 *   call 0x4fe660(proc)                ->  xray_final(proc)
 *   call 0x50b610()                    ->  xray_coalesce()
 * and two in the scheduler (0x4ff7bb, 0x4ff8e8):
 *   call computedeadlines()            ->  xray_dag()
 *   call scheduleblock(block)          ->  xray_sched(block)
 *   call selectinstruction(head, cyc)  ->  xray_select(head, cyc)
 * Without MWCC_XRAY in the environment both just call through, so the
 * patched compiler produces the same objects as the original.
 *
 * Addresses and layouts below are from the sp1p5 binary (Ghidra; the
 * PPC CodeWarrior backend decompilation, doldecomp/mweppc, has the same
 * Coloring.c with named fields). Output is line-based text, parsed by
 * xray.py:
 *   F name                       function (once per coloring pass)
 *   P class nreal nvirt k volmask spill-round next reg:state...
 *   B index succ...              basic block (coloring pass: then its
 *                                successors' indexes; none for an exit)
 *   I ptr hdr                    pcode (hdr: its 0x2e header bytes, hex)
 *   A kind class effect reg val  pcode argument
 *   N vreg flags cost degree obj name: neighbours
 *   S vreg...                    push order (first = colored first)
 *   C vreg=color/flags ...       result of colorgraph
 *   R ok                         colorgraph's result (0: spilled, retried)
 *   X name vreg:var...           a spilled pass of name (its lines dropped)
 *                                and the vregs it spilled
 *   W ptr op                     a pcode insertspillcode added after that
 *                                spill (op: pcode +0x28), in block order
 *   W overflow                   too many pcode to tell which are new
 *   T                            the buffer overflowed (dump incomplete)
 *   Z name, then B/I/A           final pcode before assembly
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

typedef void *(__stdcall *CreateFileA_t)(const char *, u32, u32, void *, u32, u32, void *);
typedef s32(__stdcall *WriteFile_t)(void *, const void *, u32, u32 *, void *);

#define pCreateFileA (*(CreateFileA_t *)0x601300)
#define pWriteFile (*(WriteFile_t *)0x6012f8)

typedef void (*build_t)(void *);
typedef s32 (*color_t)(u8 *);
typedef s32 (*classfn_t)(s32);
#define buildinterferencegraph ((build_t)0x50b5e0)
#define after_codegen ((build_t)0x4fe660)
#define colorgraph ((color_t)0x513930)
#define available_registers ((classfn_t)0x4fe3d0)
#define volatile_registers ((classfn_t)0x4fe410)

#define coloring_class (*(signed char *)0x646699)
#define n_real_registers ((s32 *)0x63a2bc)
#define used_virtual_registers ((s32 *)0x63d00c)
#define interferencegraph (*(u8 **)0x63ba40)
#define pcbasicblocks (*(u8 **)0x63a828)
#define spill_round (*(s32 *)0x63a190)
#define nonvol_list ((s32 *)0x639858)
#define n_nonvol ((s32 *)0x63a208)
#define saved_nonvol_next (*(s16 *)0x627df8)
#define saved_reg_state ((u8 *)0x627de8)

#define NODE_SIZE 0x36
#define PCODE_ARGS 0x2e
#define ARG_SIZE 0xe

static void *out;
static char *out_path;
static int state; /* 0 unknown, 1 enabled, 2 disabled */
/* In .bss (not stored in the exe). Written out only in xray_final: a
 * host call while colorinstructions is retrying after a spill crashes
 * inside wibo, so the buffer never flushes early; on overflow it stops
 * recording and the dump says so (T). */
static char buf[1 << 26];
static u32 len;
static int truncated;
static void *cur_proc;

static void flush(void) {
	/* The compiler keeps x87 state live around this point (spill costs
	 * are floats); a host call does not preserve it, so save it. */
	static u8 fpu[108];
	u32 n;
	if (len) {
		__asm__ volatile("fnsave %0" : "=m"(fpu));
		if (!out) {
			/* GENERIC_WRITE, FILE_SHARE_READ, CREATE_ALWAYS */
			out = pCreateFileA(out_path, 0x40000000, 1, 0, 2, 0x80, 0);
			if (out == (void *)-1)
				state = 2;
		}
		if (state == 1)
			pWriteFile(out, buf, len, &n, 0);
		__asm__ volatile("frstor %0" : : "m"(fpu));
		len = 0;
	}
}

static void putc_(char c) {
	if (len >= sizeof(buf) - 4) {
		truncated = 1;
		return;
	}
	buf[len++] = c;
}

static void puts_(const char *s) {
	while (*s)
		putc_(*s++);
}

static void putd(s32 v) {
	char t[12];
	int i = 0;
	u32 u = v < 0 ? -(u32)v : (u32)v;
	if (v < 0)
		putc_('-');
	do {
		t[i++] = '0' + u % 10;
		u /= 10;
	} while (u);
	while (i)
		putc_(t[--i]);
}

static void putx(u32 v) {
	int i;
	putc_('0');
	putc_('x');
	for (i = 28; i >= 0; i -= 4)
		putc_("0123456789abcdef"[(v >> i) & 15]);
}

static void puthex(const u8 *p, int n) {
	int i;
	for (i = 0; i < n; i++) {
		putc_("0123456789abcdef"[p[i] >> 4]);
		putc_("0123456789abcdef"[p[i] & 15]);
	}
}

/* The compiler's own getenv (MSL, environment cached at startup).
 * GetEnvironmentStrings from this deep in a compile intermittently
 * crashes inside wibo. */
typedef char *(*getenv_t)(const char *);
#define mw_getenv ((getenv_t)0x403730)

/* Only reads the environment (guest code). The file is opened by the
 * first flush, in xray_final: every host call happens there. */
static int keep_spilled;

static int enabled(void) {
	char *p;
	if (state == 0) {
		state = 2;
		p = mw_getenv("MWCC_XRAY");
		if (p && *p) {
			out_path = p;
			state = 1;
		}
		/* MWCC_XRAY_ALL=1: keep the passes that spilled too */
		p = mw_getenv("MWCC_XRAY_ALL");
		keep_spilled = p && *p == '1';
	}
	return state == 1;
}

/* Object name: Object +8 -> HashNameNode, name at +0xa (CodeWarrior
 * front end layout, checked against dumps by xray.py). */
static void putname(const u8 *obj) {
	const u8 *hn;
	int i;
	if (!obj) {
		putc_('-');
		return;
	}
	hn = *(const u8 *const *)(obj + 8);
	if (!hn) {
		putc_('?');
		return;
	}
	for (i = 0; i < 64 && hn[0xa + i] > ' ' && hn[0xa + i] < 0x7f; i++)
		putc_(hn[0xa + i]);
}

static u8 *node(s32 i) {
	return interferencegraph + i * NODE_SIZE;
}

static void dump_graph(void) {
	s32 cls = coloring_class, i;
	s32 nreal = n_real_registers[cls], nvirt = used_virtual_registers[cls];
	u8 *b, *pc;

	puts_("F ");
	putname((const u8 *)cur_proc);
	puts_("\nP ");
	putd(cls);
	putc_(' ');
	putd(nreal);
	putc_(' ');
	putd(nvirt);
	putc_(' ');
	putd(available_registers(cls));
	putc_(' ');
	putx(volatile_registers(cls));
	putc_(' ');
	putd(spill_round);
	/* Callee-saved order as colorgraph will see it after
	 * reset_nonvolatile_registers: next index, then reg:state pairs
	 * (state 0 = free) from the saved copy. */
	putc_(' ');
	putd(saved_nonvol_next);
	for (i = 0; i < n_nonvol[cls]; i++) {
		s32 r = nonvol_list[cls * 16 + i];
		putc_(' ');
		putd(r);
		putc_(':');
		putd(saved_reg_state[r]);
	}
	putc_('\n');

	for (b = pcbasicblocks; b; b = *(u8 **)b) {
		u8 *l;
		puts_("B ");
		putd(*(s32 *)(b + 0x1c));
		/* successors: edge list at block +0x10 (+4 next edge, +0x10
		 * the successor block; 0x4f7b30 walks it for liveness) */
		for (l = *(u8 **)(b + 0x10); l; l = *(u8 **)(l + 4)) {
			putc_(' ');
			putd(*(s32 *)(*(u8 **)(l + 0x10) + 0x1c));
		}
		putc_('\n');
		for (pc = *(u8 **)(b + 0x14); pc; pc = *(u8 **)pc) {
			s32 argc = *(s16 *)(pc + 0x2c), a;
			puts_("I ");
			putx((u32)pc);
			putc_(' ');
			puthex(pc, PCODE_ARGS);
			putc_('\n');
			for (a = 0; a < argc; a++) {
				puts_("A ");
				puthex(pc + PCODE_ARGS + a * ARG_SIZE, ARG_SIZE);
				putc_('\n');
			}
		}
	}

	for (i = nreal; i < nvirt; i++) {
		u8 *n = node(i);
		u8 *e = *(u8 **)(n + 0x32);
		s16 reg = *(s16 *)(n + 0x28);
		puts_("N ");
		putd(i);
		putc_(' ');
		putx(*(u16 *)(n + 0x2c));
		putc_(' ');
		putd(*(s32 *)(n + 0xc));
		putc_(' ');
		putd(*(s16 *)(n + 0x2e));
		putc_(' ');
		putname(*(const u8 **)(n + 4));
		putc_(':');
		while (e) {
			s16 hi = *(s16 *)(e + 0xe), lo = *(s16 *)(e + 0xc);
			putc_(' ');
			putd(hi <= reg ? lo : hi);
			e = reg < hi ? *(u8 **)(e + 4) : *(u8 **)(e + 8);
		}
		putc_('\n');
		/* the spill-cost counts 0x592340 combines into the cost above:
		 * H v L D C (node +0x10 read regions, +0x14 definitions, +0x18
		 * copies; docs/research/mwccarm-byte-spill-costs.md) */
		puts_("H ");
		putd(i);
		putc_(' ');
		putd(*(s32 *)(n + 0x10));
		putc_(' ');
		putd(*(s32 *)(n + 0x14));
		putc_(' ');
		putd(*(s32 *)(n + 0x18));
		putc_('\n');
	}
}

void dump_unions(s32 n);

/* buildinterferencegraph (0x50b5e0) runs the coalescer again on each
 * coloring pass (0x50b5f4), from a fresh parent array (0x50ac50): its
 * merges are dumped as U records too (pikmin lane 50: x[k++] counters). */
void xray_build(void *proc) {
	cur_proc = proc;
	buildinterferencegraph(proc);
	dump_unions(*(s32 *)0x63d00c);
}

s32 xray_color(u8 *pushed) {
	s32 r, i, nvirt;
	u8 *p;
	u32 mark;
	if (!enabled())
		return colorgraph(pushed);
	mark = len;
	dump_graph();
	puts_("S");
	for (p = pushed; p; p = *(u8 **)p) {
		putc_(' ');
		putd(*(s16 *)(p + 0x28));
	}
	putc_('\n');
	r = colorgraph(pushed);
	puts_("C");
	nvirt = used_virtual_registers[coloring_class];
	for (i = n_real_registers[coloring_class]; i < nvirt; i++) {
		u8 *n = node(i);
		putc_(' ');
		putd(i);
		putc_('=');
		putd(*(s16 *)(n + 0x2a));
		putc_('/');
		putx(*(u16 *)(n + 0x2c));
	}
	puts_("\nR ");
	putd(r);
	putc_('\n');
	if (!r) {
		/* Spilled: this pass is redone after insertspillcode, and only
		 * the last one is used. Keep a marker only. */
		if (!keep_spilled)
			len = mark;
		puts_("X ");
		putname((const u8 *)cur_proc);
		/* the spilled vregs: number, variable, degree */
		nvirt = used_virtual_registers[coloring_class];
		for (i = n_real_registers[coloring_class]; i < nvirt; i++) {
			u8 *n = node(i);
			if (*(u16 *)(n + 0x2c) & 1) {
				putc_(' ');
				putd(i);
				putc_(':');
				putname(*(const u8 **)(n + 4));
			}
		}
		putc_('\n');
	}
	return r;
}

/* After a spilled pass colorinstructions calls insertspillcode
 * (0x592c50), which adds loads and stores around the spilled vregs'
 * uses, then colors again. Every pcode in the blocks is recorded before
 * the call; the ones not recorded after it are the spill code. A slot
 * counts only with the current generation, so the table is never
 * cleared (a clearing loop could become a memset call, which the hook
 * cannot link). */
typedef void (*void_t)(void);
#define insertspillcode ((void_t)0x592c50)
#define SEEN_BITS 17
static u32 seen_ptr[1 << SEEN_BITS];
static u32 seen_gen[1 << SEEN_BITS];
static u32 gen;

static u32 *seen_slot(u32 p, int add) {
	u32 h = (p >> 2) * 0x9e3779b1u, i, n;
	for (n = 0; n < (1u << SEEN_BITS) / 2; n++) {
		i = ((h >> (32 - SEEN_BITS)) + n) & ((1u << SEEN_BITS) - 1);
		if (seen_gen[i] != gen) {
			if (!add)
				return 0;
			seen_gen[i] = gen;
			seen_ptr[i] = p;
			return &seen_ptr[i];
		}
		if (seen_ptr[i] == p)
			return &seen_ptr[i];
	}
	return 0;
}

void xray_spill(void) {
	u8 *b, *pc;
	s32 full = 0;
	if (!enabled()) {
		insertspillcode();
		return;
	}
	gen++;
	for (b = pcbasicblocks; b; b = *(u8 **)b)
		for (pc = *(u8 **)(b + 0x14); pc; pc = *(u8 **)pc)
			if (!seen_slot((u32)pc, 1))
				full = 1;
	insertspillcode();
	if (full) {
		puts_("W overflow\n");
		return;
	}
	for (b = pcbasicblocks; b; b = *(u8 **)b)
		for (pc = *(u8 **)(b + 0x14); pc; pc = *(u8 **)pc)
			if (!seen_slot((u32)pc, 0)) {
				puts_("W ");
				putx((u32)pc);
				putc_(' ');
				putd(*(s16 *)(pc + 0x28));
				putc_('\n');
			}
}

/* Called where the CodeGen pipeline would list FINAL CODE: the pcode in
 * final order, real registers, same pcode objects as at coloring. */
void xray_final(void *proc) {
	u8 *b, *pc;
	if (enabled()) {
		puts_("Z ");
		putname((const u8 *)proc);
		putc_('\n');
		for (b = pcbasicblocks; b; b = *(u8 **)b) {
			puts_("B ");
			putd(*(s32 *)(b + 0x1c));
			putc_('\n');
			for (pc = *(u8 **)(b + 0x14); pc; pc = *(u8 **)pc) {
				s32 argc = *(s16 *)(pc + 0x2c), a;
				puts_("I ");
				putx((u32)pc);
				putc_(' ');
				puthex(pc, PCODE_ARGS);
				putc_('\n');
				for (a = 0; a < argc; a++) {
					puts_("A ");
					puthex(pc + PCODE_ARGS + a * ARG_SIZE, ARG_SIZE);
					putc_('\n');
				}
			}
		}
		/* A final record can end at a valid operand boundary even when
		 * truncated. Emit a terminator only after the entire final dump. */
		if (!truncated) {
			puts_("E ");
			putname((const u8 *)proc);
			putc_('\n');
		}
		if (truncated)
			puts_("T dump truncated\n");
		truncated = 0;
		flush();
	}
	after_codegen(proc);
}

/* Scheduler (Scheduler.c, ARM9 machine model at 0x5e7650). The DAG of a
 * block is a list at 0x6166ba in program order; node, 0x1c bytes: +0
 * next, +8 successors (+0 next, +4 node, +8 latency), +0xc pcode, +0x10
 * latency, +0x12 rank, +0x14 earliest, +0x16 latest (deadline), +0x18
 * height, +0x1a unscheduled predecessors.
 *   D coloring critical table    a block's DAG after computedeadlines
 *   G pcode lat rank earliest latest height preds cycles: succ/lat ...
 *   O pcode...                   the block's order after scheduling */
typedef s32 (*cycles_t)(u8 *);
#define computedeadlines ((void_t)0x4ff530)
#define scheduleblock ((build_t)0x4ff750)
#define dag_head (*(u8 **)0x6166ba)
#define critical_path (*(s16 *)0x616688)
#define coloring_flag (*(s32 *)0x63a364)
#define thumb_mode (*(u8 *)0x63d4fc)
#define arm9_cycles ((cycles_t)0x4f5f90)
#define arm9_cycles_thumb ((cycles_t)0x4f6080)
#define mach_info (*(u8 **)0x616684)

/* Issue cycles as the active machine table's issue function computes
 * them (it stores them in its own state, so call the pure helper it
 * uses): 0x5e7650 uses 0x4f5f90/0x4f6080, 0x5e761c 0x4f5bd0/0x4f5d80. */
static s32 issue_cycles(u8 *pc) {
	if ((u32)mach_info == 0x5e761c)
		return thumb_mode ? ((cycles_t)0x4f5d80)(pc) : ((cycles_t)0x4f5bd0)(pc);
	return thumb_mode ? arm9_cycles_thumb(pc) : arm9_cycles(pc);
}

void xray_dag(void) {
	u8 *n, *sc;
	computedeadlines();
	if (!enabled())
		return;
	puts_("D ");
	putd(coloring_flag);
	putc_(' ');
	putd(critical_path);
	putc_(' ');
	putx((u32)mach_info);
	putc_('\n');
	for (n = dag_head; n; n = *(u8 **)n) {
		u8 *pc = *(u8 **)(n + 0xc);
		puts_("G ");
		putx((u32)pc);
		putc_(' ');
		putd(*(u16 *)(n + 0x10));
		putc_(' ');
		putd(*(u16 *)(n + 0x12));
		putc_(' ');
		putd(*(u16 *)(n + 0x14));
		putc_(' ');
		putd(*(u16 *)(n + 0x16));
		putc_(' ');
		putd(*(u16 *)(n + 0x18));
		putc_(' ');
		putd(*(s16 *)(n + 0x1a));
		putc_(' ');
		putd(issue_cycles(pc));
		putc_(':');
		for (sc = *(u8 **)(n + 8); sc; sc = *(u8 **)sc) {
			putc_(' ');
			putx((u32) * (u8 **)(*(u8 **)(sc + 4) + 0xc));
			putc_('/');
			putd(*(u16 *)(sc + 8));
		}
		putc_('\n');
	}
}

void xray_sched(void *block) {
	u8 *pc;
	scheduleblock(block);
	if (!enabled())
		return;
	puts_("Y ");
	putx((u32)block);
	putc_('\n');
	puts_("O");
	for (pc = *(u8 **)((u8 *)block + 0x14); pc; pc = *(u8 **)pc) {
		putc_(' ');
		putx((u32)pc);
	}
	putc_('\n');
}

/* Each scheduling decision (every pick, with its ready candidates):
 *   V live limit                 the pressure test's two counts, then
 *   K cycle pressure chosen: pcode/latest/uncovers/height/rank/press ...
 * pressure 1 = register pressure is high and the pick is by the press
 * estimate (0x4fea30, lower first); otherwise by deadline (latest <=
 * cycle first), more uncovered successors, greater height, then program
 * order. Rank breaks height ties only before allocation, which is also
 * the only phase using pressure mode. Candidates listed in program order. */
typedef u8 *(*select_t)(u8 *, u32);
typedef s32 (*count_t)(u8 *);
typedef u32 (*flag_t)(void);
#define selectinstruction ((select_t)0x4ff590)
#define uncovering ((count_t)0x4ff560)
#define high_pressure ((flag_t)0x4fea00)
#define pressure_cost ((count_t)0x4fea30)

u8 *xray_select(u8 *head, u32 counter) {
	u8 *n, *chosen;
	s32 ready = 0, pressure;
	typedef s32 (*can_issue_t)(u8 *);
	can_issue_t can_issue;
	if (!enabled())
		return selectinstruction(head, counter);
	can_issue = *(can_issue_t *)(mach_info + 0x10);
	counter &= 0xffff;
	for (n = head; n; n = *(u8 **)n)
		if (*(s16 *)(n + 0x1a) == 0 && *(u16 *)(n + 0x14) <= counter && can_issue(*(u8 **)(n + 0xc)))
			ready++;
	pressure = coloring_flag && (high_pressure() & 0xff);
	if (ready > 0) {
		/* V live limit: 0x616680 / 0x61667c, which high_pressure
		 * compares (limit <= live; pikmin lane 98) */
		puts_("V ");
		putd(*(s32 *)0x616680);
		putc_(' ');
		putd(*(s32 *)0x61667c);
		putc_('\n');
		puts_("K ");
		putd(counter);
		putc_(' ');
		putd(pressure);
		for (n = head; n; n = *(u8 **)n) {
			u8 *pc = *(u8 **)(n + 0xc);
			if (*(s16 *)(n + 0x1a) != 0 || *(u16 *)(n + 0x14) > counter || !can_issue(pc))
				continue;
			putc_(' ');
			putx((u32)pc);
			putc_('/');
			putd(*(u16 *)(n + 0x16));
			putc_('/');
			putd(uncovering(n));
			putc_('/');
			putd(*(u16 *)(n + 0x18));
			putc_('/');
			putd(*(u16 *)(n + 0x12));
			putc_('/');
			putd(pressure ? pressure_cost(pc) : 0);
		}
	}
	chosen = selectinstruction(head, counter);
	if (ready > 0) {
		puts_(" -> ");
		putx((u32)(chosen ? *(u8 **)(chosen + 0xc) : 0));
		putc_('\n');
	}
	return chosen;
}

/* Pcode list changes that clear a block's scheduled flag (block +0x2a
 * bit 8), so the final scheduler runs on it again: delete 0x4f8820(pc),
 * insert before 0x4f8870(anchor, pc), insert after 0x4f88f0(anchor, pc).
 * xray.py redirects all 278 calls to them here (pcode +8 block). A change
 * to a block whose flag is set, i.e. the first since it was scheduled:
 *   M op site pcode anchor coloring via block   op d/b/a; site the
 *                                     caller's return address; anchor 0 for
 *                                     a delete
 *   Y block                           before each O: the block scheduled
 * The constructors 0x4f83c0/0x4f8410 (variadic) and prepend 0x4f88c0 insert
 * through those routines for their own caller, the pass that made the
 * change: a thunk per routine keeps that caller's return address on a
 * stack (16 deep; deeper calls go straight through, never seen in
 * practice) while it runs, and an insert from inside one is logged with
 * site = that caller and via = the return address inside the routine. */
typedef void (*del_t)(u8 *);
typedef void (*ins_t)(u8 *, u8 *);

u32 wrap_stack[16];
u32 wrap_depth;
u32 wrap_target[3] = {0x4f83c0, 0x4f8410, 0x4f88c0};

#define WRAP(name, i)                                                                \
	__attribute__((naked)) void name(void) {                                     \
		__asm__("movl _wrap_depth, %ecx\n\t"                                     \
			"cmpl $16, %ecx\n\t"                                               \
			"jae 1f\n\t"                                                       \
			"popl _wrap_stack(,%ecx,4)\n\t"                                   \
			"incl _wrap_depth\n\t"                                             \
			"calll *_wrap_target+" #i "*4\n\t"                                 \
			"decl _wrap_depth\n\t"                                             \
			"movl _wrap_depth, %ecx\n\t"                                       \
			"pushl _wrap_stack(,%ecx,4)\n\t"                                  \
			"ret\n"                                                             \
			"1:\tjmpl *_wrap_target+" #i "*4");                                 \
	}
WRAP(xray_construct_before, 0)
WRAP(xray_construct_after, 1)
WRAP(xray_prepend, 2)

/* Return addresses of the list calls inside the three routines. */
static int wrapped(u32 ret) {
	return wrap_depth && (ret == 0x4f83fb || ret == 0x4f844f || ret == 0x4f88d6);
}

static void mutation(char op, u8 *pc, u8 *anchor, u8 *block, void *site) {
	u32 via = 0;
	if (wrapped((u32)site)) {
		via = (u32)site;
		site = (void *)wrap_stack[wrap_depth - 1];
	}
	puts_("M ");
	putc_(op);
	putc_(' ');
	putx((u32)site);
	putc_(' ');
	putx((u32)pc);
	putc_(' ');
	putx((u32)anchor);
	putc_(' ');
	putd(coloring_flag);
	putc_(' ');
	putx(via);
	putc_(' ');
	putx((u32)block);
	putc_('\n');
}

static int scheduled(u8 *pc) {
	return state != 2 && (*(u16 *)(*(u8 **)(pc + 8) + 0x2a) & 8) && enabled();
}

void xray_delete(u8 *pc) {
	if (scheduled(pc))
		mutation('d', pc, 0, *(u8 **)(pc + 8), __builtin_return_address(0));
	((del_t)0x4f8820)(pc);
}

void xray_insert_before(u8 *anchor, u8 *pc) {
	if (scheduled(anchor))
		mutation('b', pc, anchor, *(u8 **)(anchor + 8), __builtin_return_address(0));
	((ins_t)0x4f8870)(anchor, pc);
}

void xray_insert_after(u8 *anchor, u8 *pc) {
	if (scheduled(anchor))
		mutation('a', pc, anchor, *(u8 **)(anchor + 8), __builtin_return_address(0));
	((ins_t)0x4f88f0)(anchor, pc);
}

/* Code generation starts each statement with 0x4ffc90(weight), which
 * opens a new block (0x4f8740) when the current one (0x63a224) already
 * holds more than 100 pcodes (count, s16 at block +0x28; mwccarm-rnd).
 * xray.py redirects its 7 calls here:
 *   L old new count                   the current block changed: old held
 *                                     count pcodes when the statement began */
typedef void (*stmt_t)(u32);
#define cur_block (*(u8 **)0x63a224)

void xray_statement(u32 weight) {
	u8 *old = cur_block;
	s32 n = old ? *(s16 *)(old + 0x28) : 0;
	((stmt_t)0x4ffc90)(weight);
	if (cur_block != old && enabled()) {
		puts_("L ");
		putx((u32)old);
		putc_(' ');
		putx((u32)cur_block);
		putc_(' ');
		putd(n);
		putc_('\n');
	}
}

/* Code generation lowers each statement through one of 11 outer calls in
 * its dispatcher (docs/research/mwccarm-codegen-counting.md; mwccarm-rnd
 * Q5). xray.py redirects each to a wrapper here that records the current
 * block and its pcode count (s16 at block +0x28) before and after the call:
 *   Q site depth fnode loc oldblock oldcount newblock newcount
 * site is the call's address, depth the nesting of these calls, fnode the
 * statement node (global 0x63a89c at entry), loc 8 hex bytes at fnode +0x16
 * (its source location record; the line field is not decoded here). The
 * same block before and after gives the statement's net pcode count. */
static int lower_depth;

static void lower_rec(u32 site, u8 *fnode, u8 *ob, s32 oc) {
	if (!enabled())
		return;
	puts_("Q ");
	putx(site);
	putc_(' ');
	putd(lower_depth);
	putc_(' ');
	putx((u32)fnode);
	putc_(' ');
	if (fnode)
		puthex(fnode + 0x16, 8);
	else
		puts_("-");
	putc_(' ');
	putx((u32)ob);
	putc_(' ');
	putd(oc);
	putc_(' ');
	putx((u32)cur_block);
	putc_(' ');
	putd(cur_block ? *(s16 *)(cur_block + 0x28) : 0);
	putc_('\n');
}

#define LOWER_PRE \
	u8 *fnode = *(u8 **)0x63a89c; \
	u8 *ob = cur_block; \
	s32 oc = ob ? *(s16 *)(ob + 0x28) : 0; \
	u32 r; \
	lower_depth++;
#define LOWER_POST(site) \
	lower_depth--; \
	lower_rec(site, fnode, ob, oc); \
	return r;
#define LOWER1(name, site, target) \
	u32 name(u32 a) { LOWER_PRE r = ((u32 (*)(u32))target)(a); LOWER_POST(site) }
#define LOWER2(name, site, target) \
	u32 name(u32 a, u32 b) { LOWER_PRE r = ((u32 (*)(u32, u32))target)(a, b); LOWER_POST(site) }
#define LOWER3(name, site, target) \
	u32 name(u32 a, u32 b, u32 c) { LOWER_PRE r = ((u32 (*)(u32, u32, u32))target)(a, b, c); LOWER_POST(site) }

LOWER1(xray_lower_10, 0x50031d, 0x526270)
LOWER1(xray_lower_0c, 0x50032d, 0x500240)
LOWER1(xray_lower_0e, 0x50033d, 0x5002a0)
LOWER1(xray_lower_0d, 0x500349, 0x500270)
LOWER1(xray_lower_04, 0x500361, 0x4ffcf0)
LOWER3(xray_lower_06, 0x50037e, 0x4ffd80)
LOWER3(xray_lower_07, 0x50039e, 0x4ffd80)
LOWER1(xray_lower_03, 0x5003b6, 0x4ffd50)
LOWER1(xray_lower_02, 0x5003c0, 0x4ffd10)
LOWER3(xray_lower_08, 0x5003e5, 0x500140)
LOWER2(xray_lower_05, 0x500400, 0x5000d0)

/* Copy coalescing before coloring: CodeGen calls the driver 0x50b610 at
 * 0x471afa and (optimization level > 0) 0x471bed; for class 0 (the only
 * one coalesced on ARM) it unions the two sides of each removable copy,
 * the lower vreg becoming the root (0x50aef6), and renames operands to
 * roots (pikmin lane 32). The parent array (s16 per vreg, [0x617490],
 * length used_virtual_registers[0] at 0x63d00c) stays valid after the
 * driver returns; it is rebuilt each call, so only a call that ran (the
 * class had virtual registers) is dumped:
 *   U v root                          vreg v was merged into root */
#define coalesce_parent (*(s16 **)0x617490)
#define used_vregs (*(s32 *)0x63d00c)
#define first_vreg (*(s32 *)0x63a2bc)

void dump_unions(s32 n) {
	s32 v, r;
	if (!enabled() || !coalesce_parent)
		return;
	for (v = 0; v < n; v++) {
		for (r = v; coalesce_parent[r] != r && r >= 0 && r < n;)
			r = coalesce_parent[r];
		if (r != v) {
			puts_("U ");
			putd(v);
			putc_(' ');
			putd(r);
			putc_('\n');
		}
	}
}

void xray_coalesce(void) {
	s32 n = used_vregs;
	int ran = n != first_vreg;
	((void_t)0x50b610)();
	if (ran)
		dump_unions(n);
}
