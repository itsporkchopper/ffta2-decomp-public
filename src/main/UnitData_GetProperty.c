#include "types.h"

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

extern u8 *UnitTemplate_GetData(u8 *templateIndex);
extern u8 *UnitType_GetData(u8 *unitTypeIndex);

u32 UnitData_GetProperty(u8 *templateIndex, u8 *unitTypeIndex, s32 propertyId)
{
    u8 *dataRecord;

    if (propertyId < 0x4c) {
        propertyId = 0x4c;
    } else if (propertyId > 0xb5) {
        propertyId = 0xb5;
    }
    if (templateIndex != 0) {
        dataRecord = UnitTemplate_GetData(templateIndex);
        if (dataRecord == 0) {
            return 0;
        }
        switch (propertyId) {
        case 0x59:
            return dataRecord[1];
        case 0x4f:
            return *(u16 *)(dataRecord + 2);
        case 0x50:
            return *(u16 *)(dataRecord + 4);
        case 0x51:
            return *(u16 *)(dataRecord + 2);
        case 0x52:
            return *(u16 *)(dataRecord + 4);
        case 0x53:
            return *(u16 *)(dataRecord + 6);
        case 0x54:
            return *(u16 *)(dataRecord + 8);
        case 0x55:
            return *(u16 *)(dataRecord + 0xa);
        case 0x56:
            return *(u16 *)(dataRecord + 0xc);
        case 0x57:
            return dataRecord[0xe];
        case 0x58:
            return dataRecord[0xf];
        case 0x7d:
            return dataRecord[0x13];
        case 0xb3:
            return dataRecord[0x18];
        case 0xb4:
            return dataRecord[0x19];
        case 0xb5:
            return dataRecord[0];
        }
    }
    dataRecord = UnitType_GetData(unitTypeIndex);
    if (dataRecord == 0) {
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
        return *(u16 *)(dataRecord + 0x0);
    case 3:
        return *(u16 *)(dataRecord + 0x2);
    case 4:
        return *(u16 *)(dataRecord + 0x0);
    case 5:
        return *(u16 *)(dataRecord + 0x2);
    case 6:
        return *(u16 *)(dataRecord + 0x4);
    case 7:
        return *(u16 *)(dataRecord + 0x6);
    case 8:
        return *(u16 *)(dataRecord + 0x8);
    case 9:
        return *(u16 *)(dataRecord + 0xa);
    case 10:
        return *(u8 *)(dataRecord + 0xc);
    case 11:
        return *(u8 *)(dataRecord + 0xd);
    case 13:
        return *(u8 *)(dataRecord + 0xe);
    case 14:
        return *(u8 *)(dataRecord + 0xf);
    case 15:
        return *(u8 *)(dataRecord + 0x10);
    case 16:
        return *(u8 *)(dataRecord + 0x11);
    case 17:
        return *(u8 *)(dataRecord + 0x12);
    case 18:
        return *(u8 *)(dataRecord + 0x13);
    case 19:
        return *(u8 *)(dataRecord + 0x14);
    case 20:
        return *(u8 *)(dataRecord + 0x15);
    case 21:
        return *(u8 *)(dataRecord + 0x16);
    case 22:
        return *(u8 *)(dataRecord + 0x17);
    case 23:
        return *(u8 *)(dataRecord + 0x18);
    case 24:
        return *(u8 *)(dataRecord + 0x19);
    case 25:
        return *(u8 *)(dataRecord + 0x1a);
    case 26:
        return *(u8 *)(dataRecord + 0x1b);
    case 27:
        return *(u8 *)(dataRecord + 0x1c);
    case 28:
        return *(u8 *)(dataRecord + 0x1d);
    case 29:
        return *(u8 *)(dataRecord + 0x1e);
    case 30:
        return *(u8 *)(dataRecord + 0x1f);
    case 31:
        return *(u8 *)(dataRecord + 0x20);
    case 32:
        return *(u8 *)(dataRecord + 0x21);
    case 33:
        return *(u8 *)(dataRecord + 0x22);
    case 34:
        return *(u8 *)(dataRecord + 0x23);
    case 35:
        return *(u8 *)(dataRecord + 0x24);
    case 36:
        return *(u8 *)(dataRecord + 0x25);
    case 37:
        return *(u8 *)(dataRecord + 0x26);
    case 38:
        return *(u8 *)(dataRecord + 0x27);
    case 39:
        return *(u8 *)(dataRecord + 0x28);
    case 40:
        return *(u8 *)(dataRecord + 0x29);
    case 41:
        return *(u8 *)(dataRecord + 0x2a);
    case 42:
        return *(u8 *)(dataRecord + 0x2b);
    case 43:
        return *(u8 *)(dataRecord + 0x2c);
    case 44:
        return *(u8 *)(dataRecord + 0x2d);
    case 45:
        return *(u8 *)(dataRecord + 0x2e);
    case 46:
        return *(u8 *)(dataRecord + 0x2f);
    case 47:
        return *(u8 *)(dataRecord + 0x30);
    case 48:
        return *(u8 *)(dataRecord + 0x31);
    case 102:
        return *(u8 *)(dataRecord + 0x3f);
    case 103:
        return *(u8 *)(dataRecord + 0x40);
    case 49:
        return *(u8 *)(dataRecord + 0x32);
    case 50:
        return *(u8 *)(dataRecord + 0x33);
    case 51:
        return *(u8 *)(dataRecord + 0x34);
    case 52:
        return *(s8 *)(dataRecord + 0x35);
    case 53:
        return *(s8 *)(dataRecord + 0x36);
    case 54:
        return *(s8 *)(dataRecord + 0x37);
    case 55:
        return *(s8 *)(dataRecord + 0x38);
    case 56:
        return *(s8 *)(dataRecord + 0x39);
    case 57:
        return *(s8 *)(dataRecord + 0x3a);
    case 104:
        return *(u8 *)(dataRecord + 0x3e);
    case 58:
        return *(u8 *)(dataRecord + 0x41);
    case 59:
        return ((Bits *)(dataRecord + 0x42))->b0;
    case 60:
        return ((Bits *)(dataRecord + 0x42))->b1;
    case 61:
        return ((Bits *)(dataRecord + 0x42))->b2;
    case 62:
        return ((Bits *)(dataRecord + 0x42))->b3;
    case 63:
        return ((Bits *)(dataRecord + 0x42))->b4;
    case 64:
        return ((Bits *)(dataRecord + 0x42))->b5;
    case 65:
        return ((Bits *)(dataRecord + 0x42))->b6;
    case 66:
        return ((Bits *)(dataRecord + 0x42))->b7;
    case 67:
        return ((Bits *)(dataRecord + 0x43))->b1;
    case 68:
        return ((Bits *)(dataRecord + 0x43))->b2;
    case 69:
        return ((Bits *)(dataRecord + 0x43))->b3;
    case 70:
        return ((Bits *)(dataRecord + 0x43))->b4;
    case 71:
        return ((Bits *)(dataRecord + 0x43))->b5;
    case 72:
        return ((Bits *)(dataRecord + 0x43))->b6;
    case 73:
        return ((Bits *)(dataRecord + 0x43))->b7;
    case 74:
        return ((Bits *)(dataRecord + 0x44))->b0;
    case 75:
        return ((Bits *)(dataRecord + 0x44))->b1;
    case 76:
        return ((Bits *)(dataRecord + 0x44))->b2;
    case 77:
        return ((Bits *)(dataRecord + 0x44))->b3;
    case 78:
        return ((Bits *)(dataRecord + 0x44))->b4;
    case 79:
        return ((Bits *)(dataRecord + 0x44))->b5;
    case 80:
        return ((Bits *)(dataRecord + 0x44))->b6;
    case 81:
        return ((Bits *)(dataRecord + 0x44))->b7;
    case 82:
        return ((Bits *)(dataRecord + 0x45))->b0;
    case 83:
        return ((Bits *)(dataRecord + 0x45))->b1;
    case 84:
        return ((Bits *)(dataRecord + 0x45))->b2;
    case 85:
        return ((Bits *)(dataRecord + 0x45))->b3;
    case 86:
        return ((Bits *)(dataRecord + 0x45))->b4;
    case 87:
        return ((Bits *)(dataRecord + 0x45))->b5;
    case 88:
        return ((Bits *)(dataRecord + 0x45))->b6;
    case 89:
        return ((Bits *)(dataRecord + 0x45))->b7;
    case 90:
        return ((Bits *)(dataRecord + 0x46))->b0;
    case 91:
        return ((Bits *)(dataRecord + 0x46))->b1;
    case 92:
        return ((Bits *)(dataRecord + 0x46))->b2;
    case 93:
        return ((Bits *)(dataRecord + 0x46))->b3;
    case 94:
        return ((Bits *)(dataRecord + 0x46))->b4;
    case 95:
        return ((Bits *)(dataRecord + 0x46))->b5;
    case 96:
        return ((Bits *)(dataRecord + 0x46))->b6;
    case 97:
        return ((Bits *)(dataRecord + 0x46))->b7;
    case 98:
        return ((Bits *)(dataRecord + 0x47))->b0;
    case 99:
        return ((Bits *)(dataRecord + 0x47))->b1;
    case 100:
        return ((Bits *)(dataRecord + 0x47))->b2;
    case 101:
        return ((Bits *)(dataRecord + 0x47))->b3;
    }
    return 0;
}
