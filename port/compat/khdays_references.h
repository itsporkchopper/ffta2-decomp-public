/* What the game's C rewritten by port/tools/references needs: the reference type, the window's conversions,
 * and the numbers the build gives the data area and the function references.
 * The rewritten C is a whole translation unit already preprocessed, so this
 * is the one header it includes. */
#ifndef KHDAYS_REFERENCES_H
#define KHDAYS_REFERENCES_H

/* ffta2: the generated records' sections (khdays-port: MSVC `#pragma section`
 * and `__declspec(allocate(".khXX$m"))`); Mach-O __DATA sections, walked
 * with section$start/section$end by the runtime. */
/* static: records are only walked through the section, and one may sit at
 * block scope (a function-local static's record) */
#define KHDAYS_ALLOCATE_KHDI static __attribute__((section("__DATA,__khdi"), used))
#define KHDAYS_ALLOCATE_KHFR __attribute__((section("__DATA,__khfr"), used))
#define KHDAYS_ALLOCATE_KHRT __attribute__((section("__DATA,__khrt"), used))

/* An initialised object's copy-in record (runtime data_init): DS address,
 * host image, size, module (-1 static, -2 ITCM, -3 DTCM, -4 data area, or
 * an overlay id). khdays-port keeps it in decomp_compat.h. */
#pragma pack(push, 8)
struct khdays_data_init {
    unsigned int address;
    const void *init;
    unsigned int size;
    int module;
};
#pragma pack(pop)

/* A pointer of the game's: 4 bytes, the DS address it had. */
typedef unsigned int khdays_ref;

/* ffta2: mwcc's __alloca, on the calling context's stack (in the window) */
#ifdef KHDAYS_GAME_SIDE /* the rewritten game's files only (prepare.py HOST_CFLAGS) */
#define __alloca(n) ((khdays_ref)khdays_reference(__builtin_alloca(n)))
#endif

/* ffta2: mwcc's soft-float helpers (_fadd, _dmul, ...) take and return bit
 * patterns, as the DS passes floats in core registers; the rewrite converts
 * each argument and result from the caller's declared type
 * (emit.py softfloat_call). */
static __inline unsigned int khdays_f2u(float f) { union { float f; unsigned int u; } x; x.f = f; return x.u; }
static __inline float khdays_u2f(unsigned int u) { union { float f; unsigned int u; } x; x.u = u; return x.f; }
static __inline unsigned long long khdays_d2u(double d) { union { double d; unsigned long long u; } x; x.d = d; return x.u; }
static __inline double khdays_u2d(unsigned long long u) { union { double d; unsigned long long u; } x; x.u = u; return x.d; }

/* ffta2: a call whose implicit registers have no proven value
 * (tools/native/abi_repairs.tsv `trap`): stops the game, naming the site. */
unsigned int khdays_abi_trap(const char *caller, const char *callee, int ordinal);

/* ffta2: volatile accesses (tools/native/references/emit.py volatile_width):
 * an address in the ARM9 I/O range goes to the register model
 * (port/runtime io), any other is memory. */
unsigned int khdays_io_load(khdays_ref address, unsigned int size);
void khdays_io_store(khdays_ref address, unsigned int size, unsigned int value);
extern unsigned char *khdays_window;
/* ffta2: a loop polling memory or a register (`while (busy) {}`) waits for
 * something an interrupt or the ARM7 will do: every 1024 volatile reads,
 * time passes and pending interrupts are taken (port/runtime/events.c) */
extern unsigned int khdays_spin_count;
void khdays_spin_tick(void);
#define KHDAYS_SPIN() do { if (__builtin_expect(++khdays_spin_count >= 1024, 0)) khdays_spin_tick(); } while (0)
#define KHDAYS_IS_IO(r) ((khdays_ref)(r) - 0x04000000u < 0x01000000u)
/* CPU volatile loads count toward polling. Devices share the bus loads. */
#define KHDAYS_VACCESS(bits, type)                                                       \
    static __inline unsigned int khdays_bus_load##bits(khdays_ref r)                      \
    {                                                                                    \
        return KHDAYS_IS_IO(r) ? (type)khdays_io_load(r, (bits) / 8)                     \
                               : *(volatile type *)(khdays_window + r);                  \
    }                                                                                    \
    static __inline unsigned int khdays_vload##bits(khdays_ref r)                         \
    {                                                                                    \
        KHDAYS_SPIN();                                                                   \
        return khdays_bus_load##bits(r);                                                  \
    }                                                                                    \
    static __inline void khdays_vstore##bits(khdays_ref r, unsigned int v)                \
    {                                                                                    \
        if (KHDAYS_IS_IO(r))                                                             \
            khdays_io_store(r, (bits) / 8, (type)v);                                     \
        else                                                                             \
            *(volatile type *)(khdays_window + r) = (type)v;                             \
    }
KHDAYS_VACCESS(8, unsigned char)
KHDAYS_VACCESS(16, unsigned short)
KHDAYS_VACCESS(32, unsigned int)
/* A volatile record copied in or out whole (a bit-field member's update),
 * in the widest units its address and size allow. */
static __inline void khdays_vread(void *host, khdays_ref r, unsigned int size)
{
    unsigned int i;
    if ((r | size) % 4 == 0)
        for (i = 0; i < size; i += 4) *(unsigned int *)((unsigned char *)host + i) = khdays_vload32(r + i);
    else if ((r | size) % 2 == 0)
        for (i = 0; i < size; i += 2) *(unsigned short *)((unsigned char *)host + i) = khdays_vload16(r + i);
    else
        for (i = 0; i < size; i++) ((unsigned char *)host)[i] = khdays_vload8(r + i);
}
/* A bit-field record wider than one register written back to I/O would also
 * rewrite its neighbours: stops the game, naming the address. */
void khdays_io_wide_record(khdays_ref address, unsigned int size);
static __inline void khdays_vwrite(khdays_ref r, const void *host, unsigned int size)
{
    unsigned int i;
    if (KHDAYS_IS_IO(r) && size > 4)
        khdays_io_wide_record(r, size);
    if ((r | size) % 4 == 0)
        for (i = 0; i < size; i += 4) khdays_vstore32(r + i, *(const unsigned int *)((const unsigned char *)host + i));
    else if ((r | size) % 2 == 0)
        for (i = 0; i < size; i += 2) khdays_vstore16(r + i, *(const unsigned short *)((const unsigned char *)host + i));
    else
        for (i = 0; i < size; i++) khdays_vstore8(r + i, ((const unsigned char *)host)[i]);
}
/* 64-bit: the divider's and square root's operands; two words, low first */
static __inline unsigned long long khdays_vload64(khdays_ref r)
{
    unsigned long long lo = khdays_vload32(r);
    return lo | (unsigned long long)khdays_vload32(r + 4) << 32;
}
static __inline void khdays_vstore64(khdays_ref r, unsigned long long v)
{
    khdays_vstore32(r, (unsigned int)v);
    khdays_vstore32(r + 4, (unsigned int)(v >> 32));
}
#define KHDAYS_VLOAD64(r) khdays_vload64(r)
#define KHDAYS_VSTORE64(r, v) khdays_vstore64((r), (unsigned long long)(v))
#define KHDAYS_VLOAD8(r) khdays_vload8(r)
#define KHDAYS_VLOAD16(r) khdays_vload16(r)
#define KHDAYS_VLOAD32(r) khdays_vload32(r)
#define KHDAYS_VSTORE8(r, v) khdays_vstore8((r), (unsigned int)(v))
#define KHDAYS_VSTORE16(r, v) khdays_vstore16((r), (unsigned int)(v))
#define KHDAYS_VSTORE32(r, v) khdays_vstore32((r), (unsigned int)(v))

/* The host address of reference 0 (runtime/core/window.c). */
extern unsigned char *khdays_window;
#define KHDAYS_W(reference) ((void *)(khdays_window + (khdays_ref)(reference)))

/* A host address in the window as a reference (stops the game, naming the
 * caller, when it is not in it) -- what the port's side hands the game. */
khdays_ref khdays_reference(const void *host);
#define KHDAYS_REF(host) khdays_reference((const void *)(host))

/* The native function of a function reference (stops the game, naming it,
 * when there is none). */
typedef void (*khdays_function_pointer)(void);
khdays_function_pointer khdays_function(khdays_ref reference);
#define KHDAYS_FN(reference) khdays_function((khdays_ref)(reference))

/* What the game hands the port's side: a reference as its host address, a
 * function reference as its native function -- 0 as NULL either way. */
static __inline void *khdays_host(khdays_ref reference)
{
    return reference ? (void *)(khdays_window + reference) : (void *)0;
}
static __inline khdays_function_pointer khdays_host_function(khdays_ref reference)
{
    return reference ? khdays_function(reference) : (khdays_function_pointer)0;
}

/* A function reference the build numbers (one with no DS address: a static
 * function, the port's), and its native function: in section .khfr$m. */
#pragma pack(push, 8) /* as runtime/core/window.c reads them, whatever the files' packing */
struct khdays_function_record {
    khdays_ref reference;
    khdays_function_pointer function;
};
#pragma pack(pop)

/* A routine of the game's a native plugin may replace (references/emit.py routed): its name, the pointer every call
 * of it goes through, and its own body: in section .khrt$m (runtime/plugins/engine.c). */
#pragma pack(push, 8)
struct khdays_route_record {
    const char *name;
    void **route;
    void *body;
    void *unused; /* 32 bytes: whatever alignment the linker gives the section, no record straddles its padding */
};
#pragma pack(pop)

/* A member's offset, without <stddef.h> (whose size_t is not the game's). */
#define KHDAYS_OFFSETOF(type, member) ((khdays_ref)(unsigned long long)&(((type *)0)->member))

/* The data area's objects and the function references the build numbers
 * (build/port/gen-x64/khdays_data_area.h). */
#define KHDAYS_DATA(key) KHDAYS_DATA_##key
#define KHDAYS_FREF(name) KHDAYS_FREF_##name
#include "khdays_data_area.h"

#endif
