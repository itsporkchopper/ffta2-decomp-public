#include "types.h"

extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u32 Unit_GetDataProperty(void *, u32);
extern s32 BattleMapObject_DispatchScriptBuiltin(void *, u32);
extern const char gScriptBuiltinUnitDataProperty79QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty81QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty80QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty82QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty83QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty85QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty87QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty88QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty90QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty91QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty92QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty93QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty94QueryArgumentFormat[];
extern const char data_0211d5ac[];
extern const char data_0211d5b0[];
extern const char data_0211d5b4[];
extern const char data_0211d5b8[];
extern const char data_0211d5bc[];
extern const char data_0211d5c0[];
extern const char data_0211d5c4[];
extern const char data_0211d5c8[];
extern const char data_0211d5cc[];
extern const char data_0211d5d0[];
extern const char data_0211d5d4[];
extern const char data_0211d5d8[];
extern const char data_0211d5dc[];
extern const char data_0211d5e0[];
extern const char data_0211d5e4[];
extern const char data_0211d5e8[];
extern const char data_0211d5ec[];
extern const char data_0211d5f0[];
extern const char data_0211d5f4[];
extern const char data_0211d5f8[];
extern const char data_0211d5fc[];
extern const char data_0211d600[];
extern const char data_0211d604[];
extern const char data_0211d608[];
extern const char data_0211d60c[];
extern const char data_0211d610[];
extern const char data_0211d614[];
extern const char data_0211d618[];
extern const char data_0211d61c[];
extern const char data_0211d620[];
extern const char data_0211d624[];
extern const char data_0211d628[];
extern const char data_0211d62c[];
extern const char data_0211d630[];
extern const char data_0211d634[];
extern const char data_0211d638[];
extern const char data_0211d63c[];
extern const char data_0211d640[];
extern const char data_0211d644[];
extern const char data_0211d648[];
extern const char data_0211d64c[];
extern const char data_0211d650[];
extern const char data_0211d654[];
extern const char data_0211d658[];
extern const char data_0211d65c[];
extern const char data_0211d660[];
extern const char data_0211d664[];
extern const char data_0211d668[];
extern const char data_0211d66c[];
extern const char data_0211d670[];
extern const char data_0211d674[];
extern const char data_0211d678[];
extern const char data_0211d67c[];
extern const char data_0211d680[];
extern const char data_0211d684[];
extern const char data_0211d688[];
extern const char data_0211d68c[];
extern const char data_0211d690[];
extern const char data_0211d694[];
extern const char data_0211d698[];
extern const char data_0211d69c[];
extern const char data_0211d6a0[];
extern const char data_0211d6a4[];
extern const char data_0211d6a8[];
extern const char data_0211d6ac[];
extern const char data_0211d6b0[];
extern const char data_0211d6b4[];
extern const char data_0211d6b8[];
extern const char data_0211d6bc[];
extern const char data_0211d6c0[];
extern const char data_0211d6c4[];
extern const char data_0211d6c8[];
extern const char data_0211d6cc[];
extern const char data_0211d6d0[];
extern const char data_0211d6d4[];
extern const char data_0211d6d8[];
extern const char data_0211d6dc[];
extern const char data_0211d6e0[];

typedef struct {
    u32 pad[0x82];
    u32 f208;
} Self;

s32 ScriptBuiltin_DispatchUnitDataQueries(Self *self, u32 id)
{
    void *v;

    switch (id - 0xb00) {
    case 0:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty79QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x4f);
        return 2;
    case 1:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty81QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x51);
        return 2;
    case 2:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty80QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x50);
        return 2;
    case 3:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty82QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x52);
        return 2;
    case 4:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty83QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x53);
        return 2;
    case 5:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty85QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x55);
        return 2;
    case 6:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty87QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x57);
        return 2;
    case 7:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty88QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x58);
        return 2;
    case 8:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty90QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x5a);
        return 2;
    case 113:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty91QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x5b);
        return 2;
    case 10:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty92QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x5c);
        return 2;
    case 11:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty93QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x5d);
        return 2;
    case 12:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty94QueryArgumentFormat, &v);
        self->f208 = Unit_GetDataProperty(v, 0x5e);
        return 2;
    case 13:
        ScriptVm_ReadArguments(self, data_0211d5ac, &v);
        self->f208 = Unit_GetDataProperty(v, 0x5f);
        return 2;
    case 14:
        ScriptVm_ReadArguments(self, data_0211d5b0, &v);
        self->f208 = Unit_GetDataProperty(v, 0x60);
        return 2;
    case 15:
        ScriptVm_ReadArguments(self, data_0211d5b4, &v);
        self->f208 = Unit_GetDataProperty(v, 0x61);
        return 2;
    case 16:
        ScriptVm_ReadArguments(self, data_0211d5b8, &v);
        self->f208 = Unit_GetDataProperty(v, 0x62);
        return 2;
    case 17:
        ScriptVm_ReadArguments(self, data_0211d5bc, &v);
        self->f208 = Unit_GetDataProperty(v, 0x63);
        return 2;
    case 18:
        ScriptVm_ReadArguments(self, data_0211d5c0, &v);
        self->f208 = Unit_GetDataProperty(v, 0x64);
        return 2;
    case 19:
        ScriptVm_ReadArguments(self, data_0211d5c4, &v);
        self->f208 = Unit_GetDataProperty(v, 0x65);
        return 2;
    case 20:
        ScriptVm_ReadArguments(self, data_0211d5c8, &v);
        self->f208 = Unit_GetDataProperty(v, 0x66);
        return 2;
    case 21:
        ScriptVm_ReadArguments(self, data_0211d5cc, &v);
        self->f208 = Unit_GetDataProperty(v, 0x67);
        return 2;
    case 22:
        ScriptVm_ReadArguments(self, data_0211d5d0, &v);
        self->f208 = Unit_GetDataProperty(v, 0x68);
        return 2;
    case 23:
        ScriptVm_ReadArguments(self, data_0211d5d4, &v);
        self->f208 = Unit_GetDataProperty(v, 0x69);
        return 2;
    case 24:
        ScriptVm_ReadArguments(self, data_0211d5d8, &v);
        self->f208 = Unit_GetDataProperty(v, 0x6a);
        return 2;
    case 25:
        ScriptVm_ReadArguments(self, data_0211d5dc, &v);
        self->f208 = Unit_GetDataProperty(v, 0x6b);
        return 2;
    case 26:
        ScriptVm_ReadArguments(self, data_0211d5e0, &v);
        self->f208 = Unit_GetDataProperty(v, 0x6c);
        return 2;
    case 27:
        ScriptVm_ReadArguments(self, data_0211d5e4, &v);
        self->f208 = Unit_GetDataProperty(v, 0x6d);
        return 2;
    case 28:
        ScriptVm_ReadArguments(self, data_0211d5e8, &v);
        self->f208 = Unit_GetDataProperty(v, 0x6e);
        return 2;
    case 29:
        ScriptVm_ReadArguments(self, data_0211d5ec, &v);
        self->f208 = Unit_GetDataProperty(v, 0x6f);
        return 2;
    case 30:
        ScriptVm_ReadArguments(self, data_0211d5f0, &v);
        self->f208 = Unit_GetDataProperty(v, 0x70);
        return 2;
    case 31:
        ScriptVm_ReadArguments(self, data_0211d5f4, &v);
        self->f208 = Unit_GetDataProperty(v, 0x71);
        return 2;
    case 32:
        ScriptVm_ReadArguments(self, data_0211d5f8, &v);
        self->f208 = Unit_GetDataProperty(v, 0x72);
        return 2;
    case 33:
        ScriptVm_ReadArguments(self, data_0211d5fc, &v);
        self->f208 = Unit_GetDataProperty(v, 0x73);
        return 2;
    case 34:
        ScriptVm_ReadArguments(self, data_0211d600, &v);
        self->f208 = Unit_GetDataProperty(v, 0x74);
        return 2;
    case 35:
        ScriptVm_ReadArguments(self, data_0211d604, &v);
        self->f208 = Unit_GetDataProperty(v, 0x75);
        return 2;
    case 36:
        ScriptVm_ReadArguments(self, data_0211d608, &v);
        self->f208 = Unit_GetDataProperty(v, 0x76);
        return 2;
    case 37:
        ScriptVm_ReadArguments(self, data_0211d60c, &v);
        self->f208 = Unit_GetDataProperty(v, 0x77);
        return 2;
    case 38:
        ScriptVm_ReadArguments(self, data_0211d610, &v);
        self->f208 = Unit_GetDataProperty(v, 0x78);
        return 2;
    case 39:
        ScriptVm_ReadArguments(self, data_0211d614, &v);
        self->f208 = Unit_GetDataProperty(v, 0x79);
        return 2;
    case 40:
        ScriptVm_ReadArguments(self, data_0211d618, &v);
        self->f208 = Unit_GetDataProperty(v, 0x7a);
        return 2;
    case 41:
        ScriptVm_ReadArguments(self, data_0211d61c, &v);
        self->f208 = Unit_GetDataProperty(v, 0x7b);
        return 2;
    case 42:
        ScriptVm_ReadArguments(self, data_0211d620, &v);
        self->f208 = Unit_GetDataProperty(v, 0x7c);
        return 2;
    case 43:
        ScriptVm_ReadArguments(self, data_0211d624, &v);
        self->f208 = Unit_GetDataProperty(v, 0x7d);
        return 2;
    case 44:
        ScriptVm_ReadArguments(self, data_0211d628, &v);
        self->f208 = Unit_GetDataProperty(v, 0x7e);
        return 2;
    case 45:
        ScriptVm_ReadArguments(self, data_0211d62c, &v);
        self->f208 = Unit_GetDataProperty(v, 0x7f);
        return 2;
    case 46:
        ScriptVm_ReadArguments(self, data_0211d630, &v);
        self->f208 = Unit_GetDataProperty(v, 0x80);
        return 2;
    case 47:
        ScriptVm_ReadArguments(self, data_0211d634, &v);
        self->f208 = Unit_GetDataProperty(v, 0x81);
        return 2;
    case 48:
        ScriptVm_ReadArguments(self, data_0211d638, &v);
        self->f208 = Unit_GetDataProperty(v, 0x82);
        return 2;
    case 49:
        ScriptVm_ReadArguments(self, data_0211d63c, &v);
        self->f208 = Unit_GetDataProperty(v, 0x83);
        return 2;
    case 50:
        ScriptVm_ReadArguments(self, data_0211d640, &v);
        self->f208 = Unit_GetDataProperty(v, 0x84);
        return 2;
    case 51:
        ScriptVm_ReadArguments(self, data_0211d644, &v);
        self->f208 = Unit_GetDataProperty(v, 0x85);
        return 2;
    case 52:
        ScriptVm_ReadArguments(self, data_0211d648, &v);
        self->f208 = Unit_GetDataProperty(v, 0x86);
        return 2;
    case 55:
        ScriptVm_ReadArguments(self, data_0211d64c, &v);
        self->f208 = Unit_GetDataProperty(v, 0x87);
        return 2;
    case 58:
        ScriptVm_ReadArguments(self, data_0211d650, &v);
        self->f208 = Unit_GetDataProperty(v, 0x8a);
        return 2;
    case 59:
        ScriptVm_ReadArguments(self, data_0211d654, &v);
        self->f208 = Unit_GetDataProperty(v, 0x8b);
        return 2;
    case 65:
        ScriptVm_ReadArguments(self, data_0211d658, &v);
        self->f208 = Unit_GetDataProperty(v, 0x90);
        return 2;
    case 66:
        ScriptVm_ReadArguments(self, data_0211d65c, &v);
        self->f208 = Unit_GetDataProperty(v, 0x91);
        return 2;
    case 67:
        ScriptVm_ReadArguments(self, data_0211d660, &v);
        self->f208 = Unit_GetDataProperty(v, 0x92);
        return 2;
    case 68:
        ScriptVm_ReadArguments(self, data_0211d664, &v);
        self->f208 = Unit_GetDataProperty(v, 0x93);
        return 2;
    case 69:
        ScriptVm_ReadArguments(self, data_0211d668, &v);
        self->f208 = Unit_GetDataProperty(v, 0x94);
        return 2;
    case 70:
        ScriptVm_ReadArguments(self, data_0211d66c, &v);
        self->f208 = Unit_GetDataProperty(v, 0x95);
        return 2;
    case 71:
        ScriptVm_ReadArguments(self, data_0211d670, &v);
        self->f208 = Unit_GetDataProperty(v, 0x96);
        return 2;
    case 72:
        ScriptVm_ReadArguments(self, data_0211d674, &v);
        self->f208 = Unit_GetDataProperty(v, 0x97);
        return 2;
    case 73:
        ScriptVm_ReadArguments(self, data_0211d678, &v);
        self->f208 = Unit_GetDataProperty(v, 0x98);
        return 2;
    case 74:
        ScriptVm_ReadArguments(self, data_0211d67c, &v);
        self->f208 = Unit_GetDataProperty(v, 0x99);
        return 2;
    case 75:
        ScriptVm_ReadArguments(self, data_0211d680, &v);
        self->f208 = Unit_GetDataProperty(v, 0x9a);
        return 2;
    case 76:
        ScriptVm_ReadArguments(self, data_0211d684, &v);
        self->f208 = Unit_GetDataProperty(v, 0x9b);
        return 2;
    case 77:
        ScriptVm_ReadArguments(self, data_0211d688, &v);
        self->f208 = Unit_GetDataProperty(v, 0x9c);
        return 2;
    case 78:
        ScriptVm_ReadArguments(self, data_0211d68c, &v);
        self->f208 = Unit_GetDataProperty(v, 0x9d);
        return 2;
    case 79:
        ScriptVm_ReadArguments(self, data_0211d690, &v);
        self->f208 = Unit_GetDataProperty(v, 0x9e);
        return 2;
    case 80:
        ScriptVm_ReadArguments(self, data_0211d694, &v);
        self->f208 = Unit_GetDataProperty(v, 0x9f);
        return 2;
    case 81:
        ScriptVm_ReadArguments(self, data_0211d698, &v);
        self->f208 = Unit_GetDataProperty(v, 0xa0);
        return 2;
    case 82:
        ScriptVm_ReadArguments(self, data_0211d69c, &v);
        self->f208 = Unit_GetDataProperty(v, 0xa1);
        return 2;
    case 83:
        ScriptVm_ReadArguments(self, data_0211d6a0, &v);
        self->f208 = Unit_GetDataProperty(v, 0xa2);
        return 2;
    case 84:
        ScriptVm_ReadArguments(self, data_0211d6a4, &v);
        self->f208 = Unit_GetDataProperty(v, 0xa3);
        return 2;
    case 85:
        ScriptVm_ReadArguments(self, data_0211d6a8, &v);
        self->f208 = Unit_GetDataProperty(v, 0xa4);
        return 2;
    case 86:
        ScriptVm_ReadArguments(self, data_0211d6ac, &v);
        self->f208 = Unit_GetDataProperty(v, 0xa5);
        return 2;
    case 87:
        ScriptVm_ReadArguments(self, data_0211d6b0, &v);
        self->f208 = Unit_GetDataProperty(v, 0xa6);
        return 2;
    case 88:
        ScriptVm_ReadArguments(self, data_0211d6b4, &v);
        self->f208 = Unit_GetDataProperty(v, 0xa7);
        return 2;
    case 89:
        ScriptVm_ReadArguments(self, data_0211d6b8, &v);
        self->f208 = Unit_GetDataProperty(v, 0xa8);
        return 2;
    case 90:
        ScriptVm_ReadArguments(self, data_0211d6bc, &v);
        self->f208 = Unit_GetDataProperty(v, 0xa9);
        return 2;
    case 91:
        ScriptVm_ReadArguments(self, data_0211d6c0, &v);
        self->f208 = Unit_GetDataProperty(v, 0xaa);
        return 2;
    case 92:
        ScriptVm_ReadArguments(self, data_0211d6c4, &v);
        self->f208 = Unit_GetDataProperty(v, 0xab);
        return 2;
    case 93:
        ScriptVm_ReadArguments(self, data_0211d6c8, &v);
        self->f208 = Unit_GetDataProperty(v, 0xac);
        return 2;
    case 94:
        ScriptVm_ReadArguments(self, data_0211d6cc, &v);
        self->f208 = Unit_GetDataProperty(v, 0xad);
        return 2;
    case 95:
        ScriptVm_ReadArguments(self, data_0211d6d0, &v);
        self->f208 = Unit_GetDataProperty(v, 0xae);
        return 2;
    case 96:
        ScriptVm_ReadArguments(self, data_0211d6d4, &v);
        self->f208 = Unit_GetDataProperty(v, 0xaf);
        return 2;
    case 97:
        ScriptVm_ReadArguments(self, data_0211d6d8, &v);
        self->f208 = Unit_GetDataProperty(v, 0xb0);
        return 2;
    case 98:
        ScriptVm_ReadArguments(self, data_0211d6dc, &v);
        self->f208 = Unit_GetDataProperty(v, 0xb1);
        return 2;
    case 99:
        ScriptVm_ReadArguments(self, data_0211d6e0, &v);
        self->f208 = Unit_GetDataProperty(v, 0xb2);
        return 2;
    default:
        return BattleMapObject_DispatchScriptBuiltin(self, id);
    }
}
