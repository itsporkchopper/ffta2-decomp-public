/* Alias observer for tools/alias.py. Not a translation unit of its own:
 * alias.py appends this file to tools/xray/hook.c (it uses that file's
 * output helpers and its MWCC_XRAY switch) and builds the result into
 * build/alias/. Without MWCC_XRAY every function just calls through, so
 * the patched compiler writes the same object as the original.
 *
 * Redirected calls (sp1p5 addresses; alias.py finds the call sites):
 *   make_alias(object, offset, size)   0x559450 -> b_alias
 *   propagate_alias_to_use(pc, reg, a) 0x591bf0 -> b_prop
 *   alias of a def pcode               0x591b00 -> b_def
 *   alias displaced by (offset, size)  0x5597e0 -> b_disp
 *   scheduler overlap query (pa, pb)   0x559ba0 -> b_ovl (calls in
 *                                      0x4ff0e0..0x4ff1f0 only)
 *   xray_final's call site             0x471d6d -> b_final
 * Records (one line each, before the function's Z record):
 *   jL active op object objsize offset size alias   make_alias; active is
 *                                      the pcode being propagated to, or 0
 *   jV pc op alias                     alias read from a def pcode
 *   jU active alias offset size        displacement of an alias
 *   jE pc op reg defalias off before -> after
 *                                      propagation to the use pcode pc
 *                                      (off: pcode +0x4c)
 *   jO pa pb r aliasA/m aliasB/m       overlap query and its answer; m: the
 *                                      alias is a member of worst_case_ptr
 *   jA pc alias/m                      alias of each final pcode
 * alias: null, WCP (worst_case_ptr), WCF (worst_case_func), or
 * ptr:kind:index[:object:offset:size] (kind 0 whole object, 1 part).
 */
static void *b_active;
static void b_alias_info(void *a) {
	if (!a) {
		puts_("null");
		return;
	}
	if (a == *(void **)0x63bb40) {
		puts_("WCP");
		return;
	}
	if (a == *(void **)0x63a134) {
		puts_("WCF");
		return;
	}
	{
		u8 k = *(u8 *)((u8 *)a + 0x30);
		putx((u32)a);
		putc_(':');
		putd(k);
		putc_(':');
		putd(*(int *)((u8 *)a + 0x2c));
		if (k < 2) {
			putc_(':');
			putname(*(void **)((u8 *)a + 0x14));
			putc_(':');
			putd(*(int *)((u8 *)a + 0x18));
			putc_(':');
			putd(*(int *)((u8 *)a + 0x1c));
		}
	}
}
static int b_inwc(void *a) {
	u8 *wc = *(u8 **)0x63bb40;
	u32 *bits;
	int idx;
	if (!a || !wc)
		return -1;
	bits = *(u32 **)(wc + 0x28);
	if (!bits)
		return -2;
	idx = *(int *)((u8 *)a + 0x2c);
	return (bits[idx >> 5] >> (idx & 31)) & 1;
}
void *b_alias(void *object, int offset, int size) {
	void *a = ((void *(*)(void *, int, int))0x559450)(object, offset, size);
	if (enabled()) {
		puts_("jL ");
		putx((u32)b_active);
		putc_(' ');
		if (b_active) {
			putd(*(s16 *)((u8 *)b_active + 0x28));
			putc_(' ');
		} else
			puts_("- ");
		putname(object);
		putc_(' ');
		putd(*(s32 *)(*(u8 **)((u8 *)object + 0xc) + 2));
		putc_(' ');
		putd(offset);
		putc_(' ');
		putd(size);
		putc_(' ');
		b_alias_info(a);
		putc_('\n');
	}
	return a;
}
void b_prop(void *pc, int reg, void *al) {
	void *old = b_active;
	void *before = *(void **)((u8 *)pc + 0x1c);
	b_active = pc;
	((void (*)(void *, int, void *))0x591bf0)(pc, reg, al);
	if (enabled()) {
		void *after = *(void **)((u8 *)pc + 0x1c);
		puts_("jE ");
		putx((u32)pc);
		putc_(' ');
		putd(*(s16 *)((u8 *)pc + 0x28));
		putc_(' ');
		putd(reg);
		putc_(' ');
		b_alias_info(al);
		putc_(' ');
		putd(*(int *)((u8 *)pc + 0x4c));
		putc_(' ');
		b_alias_info(before);
		puts_(" -> ");
		b_alias_info(after);
		putc_('\n');
	}
	b_active = old;
}
void *b_def(void *pc) {
	void *a = ((void *(*)(void *))0x591b00)(pc);
	if (enabled()) {
		puts_("jV ");
		putx((u32)pc);
		putc_(' ');
		putd(*(s16 *)((u8 *)pc + 0x28));
		putc_(' ');
		b_alias_info(a);
		putc_('\n');
	}
	return a;
}
void *b_disp(void *alias, int offset, int size) {
	if (enabled()) {
		puts_("jU ");
		putx((u32)b_active);
		putc_(' ');
		b_alias_info(alias);
		putc_(' ');
		putd(offset);
		putc_(' ');
		putd(size);
		putc_('\n');
	}
	return ((void *(*)(void *, int, int))0x5597e0)(alias, offset, size);
}
s32 b_ovl(void *pa, void *pb) {
	s32 r = ((s32 (*)(void *, void *))0x559ba0)(pa, pb);
	if (enabled()) {
		void *aa = *(void **)((u8 *)pa + 0x1c), *ab = *(void **)((u8 *)pb + 0x1c);
		puts_("jO ");
		putx((u32)pa);
		putc_(' ');
		putx((u32)pb);
		putc_(' ');
		putd(r & 0xff);
		putc_(' ');
		b_alias_info(aa);
		putc_('/');
		putd(b_inwc(aa));
		putc_(' ');
		b_alias_info(ab);
		putc_('/');
		putd(b_inwc(ab));
		putc_('\n');
	}
	return r;
}
void b_final(void *proc) {
	u8 *b, *pc;
	if (enabled()) {
		for (b = pcbasicblocks; b; b = *(u8 **)b)
			for (pc = *(u8 **)(b + 0x14); pc; pc = *(u8 **)pc) {
				void *a = *(void **)(pc + 0x1c);
				if (!a)
					continue;
				puts_("jA ");
				putx((u32)pc);
				putc_(' ');
				b_alias_info(a);
				putc_('/');
				putd(b_inwc(a));
				putc_('\n');
			}
	}
	xray_final(proc);
}
