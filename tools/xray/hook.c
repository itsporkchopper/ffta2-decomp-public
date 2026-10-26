/* Register-allocation dump hook for mwccarm 2.0/sp1p5 (tools/xray.py).
 *
 * Built for i386 Windows with clang and injected into a copy of
 * mwccarm.exe as a new section; xray.py redirects two calls in
 * colorinstructions (0x513ca0) here:
 *   call buildinterferencegraph(proc)  ->  xray_build(proc)
 *   call colorgraph(simplifygraph())   ->  xray_color(pushed)
 * and one in the CodeGen pipeline (0x471d6d, after the FINAL CODE point):
 *   call 0x4fe660(proc)                ->  xray_final(proc)
 * Without MWCC_XRAY in the environment both just call through, so the
 * patched compiler produces the same objects as the original.
 *
 * Addresses and layouts below are from the sp1p5 binary (Ghidra; the
 * PPC CodeWarrior backend decompilation, doldecomp/mweppc, has the same
 * Coloring.c with named fields). Output is line-based text, parsed by
 * xray.py:
 *   F name                       function (once per coloring pass)
 *   P class nreal nvirt k volmask spill-round next reg:state...
 *   B index                      basic block
 *   I ptr hdr                    pcode (hdr: its 0x2e header bytes, hex)
 *   A kind class effect reg val  pcode argument
 *   N vreg flags cost degree obj name: neighbours
 *   S vreg...                    push order (first = colored first)
 *   C vreg=color/flags ...       result of colorgraph
 *   R ok                         colorgraph's result (0: spilled, retried)
 *   X name                       a spilled pass of name (its lines dropped)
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

static int enabled(void) {
	char *p;
	if (state == 0) {
		state = 2;
		p = mw_getenv("MWCC_XRAY");
		if (p && *p) {
			/* GENERIC_WRITE, FILE_SHARE_READ, CREATE_ALWAYS */
			out = pCreateFileA(p, 0x40000000, 1, 0, 2, 0x80, 0);
			if (out != (void *)-1)
				state = 1;
		}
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
	}
}

void xray_build(void *proc) {
	cur_proc = proc;
	buildinterferencegraph(proc);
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
		len = mark;
		puts_("X ");
		putname((const u8 *)cur_proc);
		putc_('\n');
	}
	return r;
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
		if (truncated)
			puts_("T dump truncated\n");
		truncated = 0;
		flush();
	}
	after_codegen(proc);
}
