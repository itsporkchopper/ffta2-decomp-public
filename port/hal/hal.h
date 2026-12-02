/* The HAL: C for the game's and the SDK's hand-written assembly
 * (tools/asm_functions.txt), on the window. */
#ifndef PORT_HAL_H
#define PORT_HAL_H

#include "khdays_references.h"
#include "window.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;

static inline u32 rd32(khdays_ref r) { return *(u32 *)(khdays_window + r); }
static inline u16 rd16(khdays_ref r) { return *(u16 *)(khdays_window + r); }
static inline u8 rd8(khdays_ref r) { return khdays_window[r]; }
static inline void wr32(khdays_ref r, u32 v) { *(u32 *)(khdays_window + r) = v; }
static inline void wr16(khdays_ref r, u16 v) { *(u16 *)(khdays_window + r) = v; }
static inline void wr8(khdays_ref r, u8 v) { khdays_window[r] = v; }

/* a game function reference called with word arguments */
#define DS_CALL0(fn) ((u32(*)(void))khdays_function(fn))()
#define DS_CALL1(fn, a) ((u32(*)(u32))khdays_function(fn))(a)
#define DS_CALL4(fn, a, b, c, d) ((u32(*)(u32, u32, u32, u32))khdays_function(fn))(a, b, c, d)

#endif
