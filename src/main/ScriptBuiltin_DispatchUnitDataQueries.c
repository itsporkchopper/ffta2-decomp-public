#include "script_vm.h"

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
extern const char gScriptBuiltinUnitDataProperty95QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty96QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty97QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty98QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty99QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty100QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty101QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty102QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty103QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty104QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty105QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty106QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty107QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty108QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty109QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty110QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty111QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty112QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty113QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty114QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty115QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty116QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty117QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty118QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty119QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty120QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty121QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty122QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty123QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty124QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty125QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty126QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty127QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty128QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty129QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty130QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty131QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty132QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty133QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty134QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty135QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty138QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty139QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty144QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty145QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty146QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty147QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty148QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty149QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty150QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty151QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty152QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty153QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty154QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty155QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty156QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty157QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty158QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty159QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty160QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty161QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty162QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty163QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty164QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty165QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty166QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty167QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty168QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty169QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty170QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty171QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty172QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty173QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty174QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty175QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty176QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty177QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDataProperty178QueryArgumentFormat[];

s32 ScriptBuiltin_DispatchUnitDataQueries(void *vmContext, u32 id)
{
    ScriptVm *self = vmContext;
    void *v;

    switch (id - 0xb00) {
    case 0:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty79QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x4f);
        return 2;
    case 1:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty81QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x51);
        return 2;
    case 2:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty80QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x50);
        return 2;
    case 3:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty82QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x52);
        return 2;
    case 4:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty83QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x53);
        return 2;
    case 5:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty85QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x55);
        return 2;
    case 6:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty87QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x57);
        return 2;
    case 7:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty88QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x58);
        return 2;
    case 8:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty90QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x5a);
        return 2;
    case 113:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty91QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x5b);
        return 2;
    case 10:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty92QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x5c);
        return 2;
    case 11:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty93QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x5d);
        return 2;
    case 12:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty94QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x5e);
        return 2;
    case 13:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty95QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x5f);
        return 2;
    case 14:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty96QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x60);
        return 2;
    case 15:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty97QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x61);
        return 2;
    case 16:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty98QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x62);
        return 2;
    case 17:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty99QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x63);
        return 2;
    case 18:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty100QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x64);
        return 2;
    case 19:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty101QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x65);
        return 2;
    case 20:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty102QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x66);
        return 2;
    case 21:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty103QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x67);
        return 2;
    case 22:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty104QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x68);
        return 2;
    case 23:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty105QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x69);
        return 2;
    case 24:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty106QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x6a);
        return 2;
    case 25:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty107QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x6b);
        return 2;
    case 26:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty108QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x6c);
        return 2;
    case 27:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty109QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x6d);
        return 2;
    case 28:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty110QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x6e);
        return 2;
    case 29:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty111QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x6f);
        return 2;
    case 30:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty112QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x70);
        return 2;
    case 31:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty113QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x71);
        return 2;
    case 32:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty114QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x72);
        return 2;
    case 33:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty115QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x73);
        return 2;
    case 34:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty116QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x74);
        return 2;
    case 35:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty117QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x75);
        return 2;
    case 36:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty118QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x76);
        return 2;
    case 37:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty119QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x77);
        return 2;
    case 38:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty120QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x78);
        return 2;
    case 39:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty121QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x79);
        return 2;
    case 40:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty122QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x7a);
        return 2;
    case 41:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty123QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x7b);
        return 2;
    case 42:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty124QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x7c);
        return 2;
    case 43:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty125QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x7d);
        return 2;
    case 44:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty126QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x7e);
        return 2;
    case 45:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty127QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x7f);
        return 2;
    case 46:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty128QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x80);
        return 2;
    case 47:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty129QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x81);
        return 2;
    case 48:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty130QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x82);
        return 2;
    case 49:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty131QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x83);
        return 2;
    case 50:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty132QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x84);
        return 2;
    case 51:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty133QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x85);
        return 2;
    case 52:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty134QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x86);
        return 2;
    case 55:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty135QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x87);
        return 2;
    case 58:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty138QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x8a);
        return 2;
    case 59:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty139QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x8b);
        return 2;
    case 65:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty144QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x90);
        return 2;
    case 66:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty145QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x91);
        return 2;
    case 67:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty146QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x92);
        return 2;
    case 68:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty147QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x93);
        return 2;
    case 69:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty148QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x94);
        return 2;
    case 70:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty149QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x95);
        return 2;
    case 71:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty150QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x96);
        return 2;
    case 72:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty151QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x97);
        return 2;
    case 73:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty152QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x98);
        return 2;
    case 74:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty153QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x99);
        return 2;
    case 75:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty154QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x9a);
        return 2;
    case 76:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty155QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x9b);
        return 2;
    case 77:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty156QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x9c);
        return 2;
    case 78:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty157QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x9d);
        return 2;
    case 79:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty158QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x9e);
        return 2;
    case 80:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty159QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0x9f);
        return 2;
    case 81:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty160QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xa0);
        return 2;
    case 82:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty161QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xa1);
        return 2;
    case 83:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty162QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xa2);
        return 2;
    case 84:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty163QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xa3);
        return 2;
    case 85:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty164QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xa4);
        return 2;
    case 86:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty165QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xa5);
        return 2;
    case 87:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty166QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xa6);
        return 2;
    case 88:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty167QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xa7);
        return 2;
    case 89:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty168QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xa8);
        return 2;
    case 90:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty169QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xa9);
        return 2;
    case 91:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty170QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xaa);
        return 2;
    case 92:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty171QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xab);
        return 2;
    case 93:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty172QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xac);
        return 2;
    case 94:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty173QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xad);
        return 2;
    case 95:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty174QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xae);
        return 2;
    case 96:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty175QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xaf);
        return 2;
    case 97:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty176QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xb0);
        return 2;
    case 98:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty177QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xb1);
        return 2;
    case 99:
        ScriptVm_ReadArguments(self, gScriptBuiltinUnitDataProperty178QueryArgumentFormat, &v);
        self->intResult = Unit_GetDataProperty(v, 0xb2);
        return 2;
    default:
        return BattleMapObject_DispatchScriptBuiltin(self, id);
    }
}
