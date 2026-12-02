/* Forced into every game source the native port's rewriter preprocesses
 * (tools/native/references/preprocess.py). It makes the game's GNU C
 * parseable as ISO C without changing what it means for the DS:
 * attributes and mwcc's declspecs go; everything else is the game's own. */
#ifndef FFTA2_DECOMP_COMPAT_H
#define FFTA2_DECOMP_COMPAT_H

#define __attribute__(x)
#define __declspec(x)

#endif
