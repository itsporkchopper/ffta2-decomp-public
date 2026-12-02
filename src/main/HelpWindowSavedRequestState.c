#include "types.h"

typedef struct {
    u16 contentId;
    s8 unknownOffset2;
    s8 windowVerticalOffset;
    union {
        u16 packed;
        struct {
            u8 isMessage : 1;
            u8 isItem : 1;
            u8 remainingBits : 6;
            u8 unknownOffset5;
        } bits;
    } flags;
} HelpWindowRequest;

HelpWindowRequest gHelpWindowLastRequestStorage;
