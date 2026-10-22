#include "types.h"
extern BOOL func_02010904(void);
extern u32 func_0201085c(void);
BOOL func_02010834(void) {
    if (func_02010904() != 0) {
        if (func_0201085c() == 0) return 1;
    }
    return 0;
}
