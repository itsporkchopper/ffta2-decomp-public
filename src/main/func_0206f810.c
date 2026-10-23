#include "types.h"
typedef struct { u8 *p; u8 f4; } G;
extern G data_02129a74;
extern u8 *func_020672ec(void);
extern void func_020c2e84(void);
extern void func_0201f188(void *p);
extern void func_02047f38(void);
extern void func_0207270c(u32 a);
extern void *func_0203a800(void);
extern void func_02057d50(void *p);
extern void func_0203db14(void *p);
extern void func_0203cb3c(void *p);
extern void func_020924d0(void);
extern void func_02070174(void *p);
extern void func_0206ef60(void);
extern void func_0206ed84(void);
extern void func_0206dbec(void);
#define F(o) (*(u32 *)(data_02129a74.p + (o)))
void func_0206f810(void)
{
    func_020c2e84();
    if (data_02129a74.p != 0) {
        if (F(0xc940) != 0) {
            func_0201f188((void *)*(u32 *)(func_020672ec() + 0xc940));
            *(u32 *)(func_020672ec() + 0xc940) = 0;
        }
        if (F(0xc920) != 0) {
            func_02047f38();
            F(0xc920) = 0;
        }
        func_0207270c(F(0xc91c));
        F(0xc91c) = 0;
        if (F(0xc910) != 0) {
            func_0201f188(func_0203a800());
        }
        func_02057d50(data_02129a74.p + 0x9db8);
        func_0203db14(data_02129a74.p + 0x3dec);
        func_0203cb3c(data_02129a74.p);
        func_020924d0();
        func_02070174(data_02129a74.p + 0xc46c);
        func_0206ef60();
        func_0206ed84();
        func_0206dbec();
        func_0201f188(data_02129a74.p);
    }
    data_02129a74.p = 0;
    data_02129a74.f4 = 0;
}
