#include "types.h"
extern s32 func_0201f53c(void);
extern s32 func_0201f568(void);
extern void func_020843fc(void);
extern void func_0205329c(void);
extern void func_0204bef4(void);
extern void func_020e1058(void);
extern s32 func_0208581c(void);
extern void func_0208580c();
extern void func_02084d38();
void func_02083d20(void)
{
    s32 r4 = func_0201f53c();
    func_020843fc();
    func_0205329c();
    func_0204bef4();
    switch (r4) {
    case 9:
        func_02084d38(0x34);
    case 7:
        func_02084d38(0x25);
        break;
    case 3:
        func_020e1058();
        if (func_0208581c() != 0) {
            func_02084d38(2);
            func_02084d38(3);
            func_02084d38(0xc);
            func_02084d38(0x25);
            func_02084d38(0xb);
        } else {
            func_0208580c(1);
        }
        break;
    case 2:
        func_020e1058();
        switch (func_0201f568()) {
        case 0:
            if (func_0208581c() != 0) {
                func_02084d38(2);
                func_02084d38(3);
                func_02084d38(0xc);
                func_02084d38(0x25);
                func_02084d38(0xb);
            } else {
                func_0208580c(1);
            }
            break;
        case 2:
            func_02084d38(0x10);
            func_02084d38(0x2c);
            func_02084d38(4);
            func_02084d38(0xd);
            func_02084d38(0xb);
            func_02084d38(7);
            break;
        case 3:
            func_02084d38(0x12);
            func_02084d38(0x32);
            func_02084d38(0xb);
            func_02084d38(0x27);
            func_02084d38(7);
            func_02084d38(2);
            func_02084d38(3);
            func_02084d38(0x18);
            break;
        case 5:
            func_02084d38(7);
            func_02084d38(0xb);
            func_02084d38(0x25);
            break;
        case 4:
            func_02084d38(7);
            break;
        case 6:
            func_02084d38(7);
            break;
        case 7:
            func_02084d38(0x34);
            func_02084d38(0x25);
            break;
        case 1:
        case 8:
            break;
        }
        break;
    case 4: case 5: case 6:
        func_02084d38(4);
        func_02084d38(0xd);
        func_02084d38(5);
        func_02084d38(7);
        if (r4 == 5) {
            func_02084d38(0x2c);
            func_02084d38(0x10);
            func_02084d38(0xb);
            func_02084d38(0x36);
        } else if (r4 == 6) {
            func_02084d38(0x10);
            func_02084d38(0xb);
            func_02084d38(0x36);
        } else if (r4 == 4) {
            func_02084d38(0x2c);
            func_02084d38(0x23);
            func_02084d38(0x20);
            func_02084d38(0x21);
            func_02084d38(0x25);
            func_02084d38(0xb);
        }
        break;
    case 8:
        func_02084d38(0x25);
        func_02084d38(6);
        func_02084d38(0x34);
        break;
    case 10:
        break;
    }
}
