#include "types.h"

typedef struct { void *a[16]; u32 f40; u32 f44; } H;
typedef struct { u32 f0; void *e[128]; } TT;
extern TT *gEfxCurrentSequenceResourceTable;
extern H *gEfxCurrentSequenceSlots;
extern void EfxNode_ReleaseAll(void);
extern void EfxTransform_ResetList(void);
extern void Efx_ClearSequenceContexts(void);
extern void Efx_NoopSequenceSelectionHook(void);
extern void Efx_AttachSequenceResource(s32);
extern void EfxSequence_Restart(void *);

void Efx_SelectSequenceResource(s32 id)
{
    EfxNode_ReleaseAll();
    EfxTransform_ResetList();
    gEfxCurrentSequenceSlots->f40 = 0;
    gEfxCurrentSequenceSlots->f44 = 0;
    Efx_ClearSequenceContexts();
    Efx_NoopSequenceSelectionHook();
    {
        TT *t = gEfxCurrentSequenceResourceTable;
        if (t->e[id] == 0) {
            if (id == 1) {
                goto c1;
b1:
                if (t->e[id] != 0) {
                    Efx_AttachSequenceResource(id);
                    goto out;
                }
                id++;
c1:
                if (id < 0x80) goto b1;
                t = 0;
                goto out;
            }
        } else {
            Efx_AttachSequenceResource(id);
        }
    }
out:
    id = 0;
    goto c2;
b2:
    if (gEfxCurrentSequenceSlots->a[id] != 0) EfxSequence_Restart(gEfxCurrentSequenceSlots->a[id]);
    id++;
c2:
    if (id < 0x10) goto b2;
}
