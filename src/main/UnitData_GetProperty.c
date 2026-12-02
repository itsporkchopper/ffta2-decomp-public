#include "unit_data.h"

typedef struct Bits {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} Bits;


u32 UnitData_GetProperty(u8 *templateIndex, u8 *unitTypeIndex, s32 propertyId)
{
    UnitTemplateData *templateData;
    UnitTypeData *typeData;

    if (propertyId < 0x4c) {
        propertyId = 0x4c;
    } else if (propertyId > 0xb5) {
        propertyId = 0xb5;
    }
    if (templateIndex != 0) {
        templateData = UnitTemplate_GetData((s32)templateIndex);
        if (templateData == 0) {
            return 0;
        }
        switch (propertyId) {
        case 0x59:
            return templateData->unk_01;
        case 0x4f:
            return templateData->unk_02;
        case 0x50:
            return templateData->unk_04;
        case 0x51:
            return templateData->unk_02;
        case 0x52:
            return templateData->unk_04;
        case 0x53:
            return templateData->unk_06;
        case 0x54:
            return templateData->unk_08;
        case 0x55:
            return templateData->unk_0a;
        case 0x56:
            return templateData->unk_0c;
        case 0x57:
            return templateData->unk_0e;
        case 0x58:
            return templateData->unk_0f;
        case 0x7d:
            return templateData->unk_13;
        case 0xb3:
            return templateData->unk_18;
        case 0xb4:
            return templateData->unk_19;
        case 0xb5:
            return templateData->unk_00;
        }
    }
    typeData = UnitType_GetData((s32)unitTypeIndex);
    if (typeData == 0) {
        return 0;
    }
    switch (propertyId - 0x4d) {
    case 0:
        return (u32)(unitTypeIndex + 0x3e8);
    case 1:
        return (u32)(unitTypeIndex + 0x9470);
    case 12:
        return 0;
    case 2:
        return typeData->unk_00;
    case 3:
        return typeData->unk_02;
    case 4:
        return typeData->unk_00;
    case 5:
        return typeData->unk_02;
    case 6:
        return typeData->unk_04;
    case 7:
        return typeData->unk_06;
    case 8:
        return typeData->unk_08;
    case 9:
        return typeData->unk_0a;
    case 10:
        return typeData->unk_0c;
    case 11:
        return typeData->unk_0d;
    case 13:
        return typeData->unk_0e;
    case 14:
        return typeData->unk_0f;
    case 15:
        return typeData->unk_10;
    case 16:
        return typeData->unk_11;
    case 17:
        return typeData->unk_12;
    case 18:
        return typeData->unk_13;
    case 19:
        return typeData->unk_14;
    case 20:
        return typeData->unk_15;
    case 21:
        return typeData->unk_16;
    case 22:
        return typeData->unk_17;
    case 23:
        return typeData->unk_18;
    case 24:
        return typeData->unk_19;
    case 25:
        return typeData->unk_1a;
    case 26:
        return typeData->unk_1b;
    case 27:
        return typeData->unk_1c;
    case 28:
        return typeData->unk_1d;
    case 29:
        return typeData->unk_1e;
    case 30:
        return typeData->unk_1f;
    case 31:
        return typeData->unk_20;
    case 32:
        return typeData->elementResistance[0];
    case 33:
        return typeData->elementResistance[1];
    case 34:
        return typeData->elementResistance[2];
    case 35:
        return typeData->elementResistance[3];
    case 36:
        return typeData->elementResistance[4];
    case 37:
        return typeData->elementResistance[5];
    case 38:
        return typeData->elementResistance[6];
    case 39:
        return typeData->elementResistance[7];
    case 40:
        return typeData->unk_29;
    case 41:
        return typeData->unk_2a;
    case 42:
        return typeData->unk_2b;
    case 43:
        return typeData->unk_2c;
    case 44:
        return typeData->unk_2d;
    case 45:
        return typeData->abilityGroupId;
    case 46:
        return typeData->unk_2f;
    case 47:
        return typeData->unk_30;
    case 48:
        return typeData->unk_31;
    case 102:
        return typeData->unk_3f;
    case 103:
        return typeData->unk_40;
    case 49:
        return typeData->unk_32;
    case 50:
        return typeData->unk_33;
    case 51:
        return typeData->unk_34;
    case 52:
        return typeData->unk_35[0];
    case 53:
        return typeData->unk_35[1];
    case 54:
        return typeData->unk_35[2];
    case 55:
        return typeData->unk_35[3];
    case 56:
        return typeData->unk_35[4];
    case 57:
        return typeData->unk_35[5];
    case 104:
        return typeData->unk_3e;
    case 58:
        return typeData->requirementIndex;
    case 59:
        return ((Bits *)&typeData->typeFlags)->b0;
    case 60:
        return ((Bits *)&typeData->typeFlags)->b1;
    case 61:
        return ((Bits *)&typeData->typeFlags)->b2;
    case 62:
        return ((Bits *)&typeData->typeFlags)->b3;
    case 63:
        return ((Bits *)&typeData->typeFlags)->b4;
    case 64:
        return ((Bits *)&typeData->typeFlags)->b5;
    case 65:
        return ((Bits *)&typeData->typeFlags)->b6;
    case 66:
        return ((Bits *)&typeData->typeFlags)->b7;
    case 67:
        return ((Bits *)&typeData->equipMask[0])->b1;
    case 68:
        return ((Bits *)&typeData->equipMask[0])->b2;
    case 69:
        return ((Bits *)&typeData->equipMask[0])->b3;
    case 70:
        return ((Bits *)&typeData->equipMask[0])->b4;
    case 71:
        return ((Bits *)&typeData->equipMask[0])->b5;
    case 72:
        return ((Bits *)&typeData->equipMask[0])->b6;
    case 73:
        return ((Bits *)&typeData->equipMask[0])->b7;
    case 74:
        return ((Bits *)&typeData->equipMask[1])->b0;
    case 75:
        return ((Bits *)&typeData->equipMask[1])->b1;
    case 76:
        return ((Bits *)&typeData->equipMask[1])->b2;
    case 77:
        return ((Bits *)&typeData->equipMask[1])->b3;
    case 78:
        return ((Bits *)&typeData->equipMask[1])->b4;
    case 79:
        return ((Bits *)&typeData->equipMask[1])->b5;
    case 80:
        return ((Bits *)&typeData->equipMask[1])->b6;
    case 81:
        return ((Bits *)&typeData->equipMask[1])->b7;
    case 82:
        return ((Bits *)&typeData->equipMask[2])->b0;
    case 83:
        return ((Bits *)&typeData->equipMask[2])->b1;
    case 84:
        return ((Bits *)&typeData->equipMask[2])->b2;
    case 85:
        return ((Bits *)&typeData->equipMask[2])->b3;
    case 86:
        return ((Bits *)&typeData->equipMask[2])->b4;
    case 87:
        return ((Bits *)&typeData->equipMask[2])->b5;
    case 88:
        return ((Bits *)&typeData->equipMask[2])->b6;
    case 89:
        return ((Bits *)&typeData->equipMask[2])->b7;
    case 90:
        return ((Bits *)&typeData->equipMask[3])->b0;
    case 91:
        return ((Bits *)&typeData->equipMask[3])->b1;
    case 92:
        return ((Bits *)&typeData->equipMask[3])->b2;
    case 93:
        return ((Bits *)&typeData->equipMask[3])->b3;
    case 94:
        return ((Bits *)&typeData->equipMask[3])->b4;
    case 95:
        return ((Bits *)&typeData->equipMask[3])->b5;
    case 96:
        return ((Bits *)&typeData->equipMask[3])->b6;
    case 97:
        return ((Bits *)&typeData->equipMask[3])->b7;
    case 98:
        return ((Bits *)&typeData->equipMask[4])->b0;
    case 99:
        return ((Bits *)&typeData->equipMask[4])->b1;
    case 100:
        return ((Bits *)&typeData->equipMask[4])->b2;
    case 101:
        return ((Bits *)&typeData->equipMask[4])->b3;
    }
    return 0;
}
