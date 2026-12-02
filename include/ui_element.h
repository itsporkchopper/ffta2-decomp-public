#ifndef FFTA2_UI_ELEMENT_H
#define FFTA2_UI_ELEMENT_H

#include "types.h"
#include "assert_size.h"

/*
 * UI layout elements: the records a UI object builds from one layout of a
 * UI resource and draws every frame.
 *
 * UiElements_BuildFromLayout (src/main/UiElementRuntime.c:227-326) finds the
 * layout (UiResource_FindLayoutById), sums 4 bytes per element plus each
 * element's runtime size (:288-294), allocates that one block from heap 3
 * and zero-fills it (:304-306). The block is an array of elementCount
 * element pointers followed by the elements themselves, packed with no
 * padding (:312, :317, :350). There is no fixed-stride element pool: the
 * stride is the kind's runtime size.
 *
 *   kind  descriptor  runtime  type                 init (BuildFromLayout :335-348)
 *   1     0x14        0x20     UiCallbackElement    UiElement_InitCallbackData
 *   2     0x18        0x24     UiImageElement       UiImage_InitFromDescriptor
 *   3     0x10        0x28     UiTextElement        UiText_InitElementData
 *   4     0x18        0x18     UiChildListElement   UiElement_InitChildList
 * Sizes: UiElement_GetDescriptorSize and UiElement_GetRuntimeSize
 * (UiElementRuntime.c:184-214). Every other kind returns 0 from both; kind
 * 0 has empty cases in UiElements_ReleaseStorage (:389) and UiElements_Draw
 * (:482); whether any layout holds a kind-0 element is not checked.
 *
 * Every kind starts with the 0x14-byte UiElement; the kind types embed it as
 * `header`. Code that only reads the common fields takes a UiElement *.
 * UiElement_FindById (src/main/UiElement_FindById.c:3-18) scans
 * storage->elements for the element whose descriptor id matches; its
 * prototype stays in each source (about 40 spellings of the return and
 * parameter types are part of the matched code, as with unit.h).
 *
 * The storage lives in a UI object at +0x24 (UiObj_InitRecord.c:37,
 * UiObj_ReleaseRecord.c:14, UiObj_RenderWithContext.c:95). A kind-4 element
 * builds a second storage in the child list's render object, which its list
 * draws once per visible cell (UiElementRuntime.c:172-178,
 * UiList_DrawItems.c:57-79).
 *
 * Fields carry the file:line of a reader or writer (src/main/ unless the
 * path says otherwise); unk_ fields have no proven meaning. Where the
 * matched code reads one halfword both signed and unsigned, both spellings
 * are given (xBits etc., as in sprite_instance.h).
 */

#define UI_LAYOUT_HEADER_SIZE 0xc
#define UI_ELEMENT_DESCRIPTOR_SIZE 0x10
#define UI_CALLBACK_ELEMENT_DESCRIPTOR_SIZE 0x14
#define UI_IMAGE_ELEMENT_DESCRIPTOR_SIZE 0x18
#define UI_CHILD_LIST_ELEMENT_DESCRIPTOR_SIZE 0x18
#define UI_ELEMENT_SIZE 0x14
#define UI_CALLBACK_ELEMENT_SIZE 0x20
#define UI_IMAGE_ELEMENT_SIZE 0x24
#define UI_TEXT_ELEMENT_SIZE 0x28
#define UI_CHILD_LIST_ELEMENT_SIZE 0x18
#define UI_ELEMENT_STORAGE_SIZE 0x20

/* UiElement.kind and UiElementDescriptor.kind */
#define UI_ELEMENT_KIND_CALLBACK 1   /* draw callback and a span of associated elements */
#define UI_ELEMENT_KIND_IMAGE 2
#define UI_ELEMENT_KIND_TEXT 3
#define UI_ELEMENT_KIND_CHILD_LIST 4

/* UiElementDescriptor.flags bits */
#define UI_ELEMENT_DESCRIPTOR_FLAG_VISIBLE 0x1    /* initial UiElement.visible (UiElementRuntime.c:280, UiElements_RestoreEnabledFlags.c:13) */
#define UI_ELEMENT_DESCRIPTOR_FLAG_SCROLLBAR 0x20 /* kind 4: list scrollbar enabled (UiElementRuntime.c:165) */
/* Bits 1, 2-3 and 4 are copied into UiElement bits 23, 24-25 and 26 (UiElementRuntime.c:290-292). */

/* UiElement.flagsWord masks, for code that reads or writes the whole word */
#define UI_ELEMENT_FLAG_VISIBLE 0x400000        /* bit 22, UiElement.visible */
#define UI_ELEMENT_FLAG_DIMMED 0x8000000         /* bit 27, UiElement.dimmed */
#define UI_ELEMENT_FLAG_IMAGE_WIDTH_OVERRIDE 0x20000000 /* bit 29, UiElement.imageWidthOverride */
#define UI_ELEMENT_FLAG_BOUNDS_COLLECTION 0x40000000 /* bit 30, UiElement.boundsCollectionEnabled */

/* UiImageElement.drawMode bits */
#define UI_IMAGE_DRAW_MODE_OFFSET_MASK 0x7      /* 0 or bit 2 set: no offset; 1: negated sine x offset; 2, 3: sine x offset (UiElementRuntime.c:504-523) */
#define UI_IMAGE_DRAW_MODE_UI_POLYGON_IDS 0x10  /* polygon id from UiImage_NextPolygonId (UiElementRuntime.c:123-127); UiElement_SetAssociatedImagesUseUiPolygonIds.c:16 */

/* UiTextElement.textFlags bits */
#define UI_TEXT_FLAG_BUFFER_NOT_OWNED 0x1       /* the buffer is not freed or reallocated (UiText_ReleaseElementData.c:8, UiText_SetMessage.c:21) */

struct UiElement;
struct UiElementStorage;
struct UiList;

/*
 * Layout header in a UI resource (UiResource_FindLayoutById result);
 * descriptors follow at +0xc (UiLayout_GetElementData.c:5).
 */
typedef struct UiLayoutHeader {
    u8 elementCount;                /* 0x00 UiElementRuntime.c:246 */
    u8 unk_01;                      /* 0x01 stored << 15 in UiElementStorage.unk_14 (UiElementRuntime.c:267) */
    u8 unk_02[2];                   /* 0x02 */
    s16 originX;                    /* 0x04 subtracted from descriptor x (UiElementRuntime.c:281, UiElement_GetLayoutRelativeX.c:5) */
    s16 originY;                    /* 0x06 UiElementRuntime.c:282 */
    u16 width;                      /* 0x08 layout size: the window rect (EventMessage_HandleSegmentedTextPanelMessage.c:75); */
                                    /*      for a kind-4 cell layout, the cell size (UiElementRuntime.c:150, :160) */
    u16 height;                     /* 0x0a EventMessage_HandleSegmentedTextPanelMessage.c:75; UiElementRuntime.c:151, :160 */
} UiLayoutHeader;
SYSTEM_DATA_ASSERT_SIZE(UiLayoutHeader, UI_LAYOUT_HEADER_SIZE);

/*
 * Element descriptor: the layout's record for one element. Records are
 * packed by kind (UiElement_GetDescriptorSize, UiElementRuntime.c:253, :310).
 * The code writes into descriptors (UiImage_InitFromDescriptor.c:50, :54).
 */
typedef struct UiElementDescriptor {
    u16 elementId;                  /* 0x00 UiElement_FindById.c:10; UiElement_GetAssociatedRecordSpan.c:14 */
    u16 parentId;                   /* 0x02 id of the kind-1 element it belongs to (UiElement_GetAssociatedRecordSpan.c:23) */
    u8 elementIndex;                /* 0x04 its index in storage->elements (UiElement_SetVisibleWithChildren.c:10) */
    u8 kind;                        /* 0x05 UI_ELEMENT_KIND_* (UiElementRuntime.c:252, :279, :294) */
    u8 flags;                       /* 0x06 UI_ELEMENT_DESCRIPTOR_FLAG_* (UiElementRuntime.c:280, :290-292) */
    u8 unk_07;                      /* 0x07 */
    s16 x;                          /* 0x08 layout position (UiElementRuntime.c:281, UiElement_GetLayoutRelativeX.c:5) */
    s16 y;                          /* 0x0a UiElementRuntime.c:282 */
    union {
        s16 width;                  /* 0x0c UiElementRuntime.c:283 */
        u16 widthBits;              /* 0x0c read unsigned (UiElementRuntime.c:79) */
    };
    s16 height;                     /* 0x0e UiElementRuntime.c:284 */
} UiElementDescriptor;
SYSTEM_DATA_ASSERT_SIZE(UiElementDescriptor, UI_ELEMENT_DESCRIPTOR_SIZE);

typedef struct UiCallbackElementDescriptor {
    UiElementDescriptor header;     /* 0x00 */
    u8 associatedMatchCount;        /* 0x10 copied to the element (UiElement_InitCallbackData.c:7) */
    u8 numberMode;                  /* 0x11 1 = digit images follow (UiNumber_SetValue.c:10) */
    s16 digitRectBase;              /* 0x12 texture rect of digit 0 (UiNumber_SetValue.c:20, UiElementRuntime.c:66) */
} UiCallbackElementDescriptor;
SYSTEM_DATA_ASSERT_SIZE(UiCallbackElementDescriptor, UI_CALLBACK_ELEMENT_DESCRIPTOR_SIZE);

typedef struct UiImageElementDescriptor {
    UiElementDescriptor header;     /* 0x00 */
    u8 firstColorIndex;             /* 0x10 UiImage_InitFromDescriptor.c:40 */
    u8 secondColorIndex;            /* 0x11 UiImage_InitFromDescriptor.c:40 */
    u8 paletteIndexPlusOne;         /* 0x12 0: use defaultPaletteIndex (UiImage_InitFromDescriptor.c:28-34) */
    u8 drawFlags;                   /* 0x13 bits 0, 1 cleared for 1-pixel rects (UiImage_InitFromDescriptor.c:50, :54) */
                                    /*      and read by UiImage_DrawQuad.c:87, :97; bits 2-3 corner color mode */
                                    /*      (UiImage_InitFromDescriptor.c:40); bits 4-5 drawMode (:38) */
    u8 textureId;                   /* 0x14 UiImage_InitFromDescriptor.c:24, UiElements_UpdateImageTextureBindings.c:24 */
    u8 rectIndex;                   /* 0x15 UiImage_InitFromDescriptor.c:25, UiImage_GetDescriptorTextureRectIndex.c:5 */
    u8 opacityWeight;               /* 0x16 UiImage_InitFromDescriptor.c:26 */
    u8 defaultPaletteIndex;         /* 0x17 UiImage_InitFromDescriptor.c:30 */
} UiImageElementDescriptor;
SYSTEM_DATA_ASSERT_SIZE(UiImageElementDescriptor, UI_IMAGE_ELEMENT_DESCRIPTOR_SIZE);

typedef struct UiChildListElementDescriptor {
    UiElementDescriptor header;     /* 0x00 */
    u8 layoutId;                    /* 0x10 the cell layout (UiElementRuntime.c:143, :176) */
    u8 rowCount;                    /* 0x11 UiElementRuntime.c:155, :163, :173 */
    u8 columnCount;                 /* 0x12 UiElementRuntime.c:154, :164, :174 */
    u8 scrollbarTrackColorIndex;    /* 0x13 UiElementRuntime.c:166 */
    u8 scrollbarThumbColorIndex;    /* 0x14 UiElementRuntime.c:167 */
    u8 unk_15[3];                   /* 0x15 */
} UiChildListElementDescriptor;
SYSTEM_DATA_ASSERT_SIZE(UiChildListElementDescriptor, UI_CHILD_LIST_ELEMENT_DESCRIPTOR_SIZE);

/* The fields every kind shares. */
typedef struct UiElement {
    UiElementDescriptor *descriptor; /* 0x00 UiElementRuntime.c:277 */
    struct UiElementStorage *storage; /* 0x04 the owning storage (UiElementRuntime.c:285) */
    union {
        u32 flagsWord;              /* 0x08 zeroed whole (UiElementRuntime.c:278) */
        struct {
            u32 opacityWeight : 8;  /* 0x08 bits 0-7: 0x1f at build (UiElementRuntime.c:286); opacity * w >> 7 (:434); */
                                    /*      UiImage_SetOpacityWeight.c:5, UiElement_SetOpacityWeightWithChildren.c:9 */
            u32 intensityWeight : 8; /* bits 8-15: 0x1f at build (UiElementRuntime.c:287); :435; UiElement_SetIntensityWeight.c:5 */
            u32 unk_16 : 3;         /* bits 16-18 */
            u32 kind : 3;           /* bits 19-21 UI_ELEMENT_KIND_* (UiElementRuntime.c:279, :440) */
            u32 visible : 1;        /* bit 22: draw skips the element when 0 (UiElementRuntime.c:422); descriptor flag 0x1 */
                                    /*      (:321, UiElements_RestoreEnabledFlags.c:13); UiElement_SetVisibleWithChildren.c:8 */
            u32 offsetGlyphPassEnabled : 1; /* bit 23 = descriptor flag bit 1 (UiElementRuntime.c:290); text: UiText_SetOffsetGlyphPassEnabled.c:5, */
                                    /*      read UiText_DrawElement.c:42, :54 (name from the setter) */
            u32 textAlignment : 2;  /* bits 24-25 = descriptor flag bits 2-3 (UiElementRuntime.c:291); text: 1 right, 2 centre */
                                    /*      (UiText_DrawElement.c:32-38); UiText_SetAlignment.c:5 */
            u32 zeroPadDigits : 1;  /* bit 26 = descriptor flag bit 4 (UiElementRuntime.c:292); kind 1: digits zero-padded */
                                    /*      (UiNumber_SetValue.c:16, UiElementRuntime.c:51-53) */
            u32 dimmed : 1;         /* bit 27: intensity halved at draw (UiElementRuntime.c:437-438); UiElement_SetDimmedWithChildren.c:8 */
            u32 imageColorZeroOpaque : 1; /* bit 28: image (UiImage_DrawQuad.c:110) */
            u32 imageWidthOverride : 1; /* bit 29: image width set by UiImage_SetWidthPercent (UiElementRuntime.c:85), read */
                                    /*      UiImage_DrawQuad.c:75; cleared at build (UiElementRuntime.c:293) */
            u32 boundsCollectionEnabled : 1; /* bit 30: kind 1 appends its bounds (UiElementRuntime.c:444-445) */
            u32 drawDepthCaptureEnabled : 1; /* bit 31: kind 1 stores the draw depth in the storage (UiElementRuntime.c:447-448) */
        };
    };
    union {
        struct {
            s16 x;                  /* 0x0c layout-relative: descriptor x - origin x (UiElementRuntime.c:281); :423 */
            s16 y;                  /* 0x0e UiElementRuntime.c:282; :424 */
            s16 width;              /* 0x10 UiElementRuntime.c:283; UiElement_InvokeDrawCallback.c:8 */
            s16 height;             /* 0x12 UiElementRuntime.c:284; UiElement_InvokeDrawCallback.c:11 */
        };
        struct {                    /* the same halfwords read unsigned (UiElementRuntime.c:425, UiImage_DrawQuad.c:65-68) */
            u16 xBits;
            u16 yBits;
            u16 widthBits;
            u16 heightBits;
        };
    };
} UiElement;
SYSTEM_DATA_ASSERT_SIZE(UiElement, UI_ELEMENT_SIZE);

/* Kind 1. The associated elements follow it in storage->elements. */
typedef struct UiCallbackElement {
    UiElement header;               /* 0x00 */
    u32 callbackData;               /* 0x14 first callback argument (UiElement_SetDrawCallback.c:5, UiElement_InvokeDrawCallback.c:13) */
    void (*drawCallback)(u32 callbackData, s32 x, s32 y, u32 zero, struct UiCallbackElement *element, void *renderContext);
                                    /* 0x18 UiElement_SetDrawCallback.c:6; called when nonzero (UiElementRuntime.c:450-451) */
    u8 callbackFlags;               /* 0x1c bit 0: x + width, bit 1: y + height (UiElement_InvokeDrawCallback.c:7-12) */
    u8 associatedMatchCount;        /* 0x1d associated elements to count (UiElement_InitCallbackData.c:7, */
                                    /*      UiElement_GetAssociatedRecordSpan.c); digit count (UiNumber_SetValue.c:20) */
    u16 associatedRecordSpan;       /* 0x1e elements that follow (UiElementRuntime.c:320, UiElement_SetVisibleWithChildren.c:17) */
} UiCallbackElement;
SYSTEM_DATA_ASSERT_SIZE(UiCallbackElement, UI_CALLBACK_ELEMENT_SIZE);

/* Kind 2. UiNumber_UpdateDigitImages steps through consecutive images (UiElementRuntime.c:69). */
typedef struct UiImageElement {
    UiElement header;               /* 0x00 */
    void *texture;                  /* 0x14 UiResource_ResolveTexture result (UiImage_InitFromDescriptor.c:24, */
                                    /*      UiElements_UpdateImageTextureBindings.c:22-24); UiImage_SetTexture.c:5 */
    u8 firstColorIndex;             /* 0x18 UiImage_SetColorIndices.c:6; UiImage_DrawQuad.c:142 */
    u8 secondColorIndex;            /* 0x19 UiImage_SetColorIndices.c:7; UiImage_DrawQuad.c:152 */
    u8 rectIndex;                   /* 0x1a texture rect (UiImage_InitFromDescriptor.c:25, UiImage_DrawQuad.c:70); UiImage_SetTextureRectIndex.c:5 */
    u8 polygonId;                   /* 0x1b UiImage_DrawQuad.c:134; UiElementRuntime.c:122-132; UiImage_SetRelativePolygonId.c:5 */
    u8 paletteIndex;                /* 0x1c UiImage_InitFromDescriptor.c:34, UiImage_GetPaletteAddress.c:15 */
    u8 paletteBank;                 /* 0x1d UiImage_GetPaletteAddress.c:14; UiImage_SetPaletteBank.c:5 */
    u16 tintColor;                  /* 0x1e 0x7fff at init (UiImage_InitFromDescriptor.c:39); UiImage_DrawQuad.c:141; UiElement_SetColor.c:8 */
    u8 cornerColorMode;             /* 0x20 UiImage_SetColorIndices.c:5; UiImage_DrawQuad.c:143 */
    u8 drawMode;                    /* 0x21 UI_IMAGE_DRAW_MODE_* (UiImage_InitFromDescriptor.c:38) */
    s8 phaseStep;                   /* 0x22 offset animation step (UiElementRuntime.c:510-526) */
    s8 phaseIndex;                  /* 0x23 offset animation phase 0-2 (UiElementRuntime.c:507-530) */
} UiImageElement;
SYSTEM_DATA_ASSERT_SIZE(UiImageElement, UI_IMAGE_ELEMENT_SIZE);

/* Kind 3. */
typedef struct UiTextElement {
    UiElement header;               /* 0x00 */
    u16 uploadMark;                 /* 0x14 per-cell bits when the storage has perCellTextBuffers (UiText_TestUploadMark.c:6-9, */
                                    /*      UiText_MarkUpload.c:6-9); cleared UiElements_ClearTextUploadMarks.c */
    u16 bufferHeapSelector;         /* 0x16 nonzero: buffer in heap 8, else heap 1 (UiText_ReleaseElementData.c:10-12, UiText_RebuildBuffer.c:25) */
    s32 bufferAddress;              /* 0x18 glyph buffer, -1 = none (UiText_InitElementData.c:12-16, UiText_GetBufferAddress.c:6-9) */
    s32 unk_1c;                     /* 0x1c second Msg_GetString output (UiText_SetMessage.c:19); passed with text to */
                                    /*      Text_GetLineWidth (UiText_DrawElement.c:32) and Text_BuildGlyphUpload */
    s32 text;                       /* 0x20 0 = nothing to draw (UiText_DrawElement.c:18); UiText_SetString.c:18 */
    u16 color;                      /* 0x24 0x7fff at init (UiText_InitElementData.c:19); UiText_SetColor.c:5 */
    u8 paletteIndex;                /* 0x26 UiText_InitElementData.c:20; UiText_SetPaletteIndex.c:5 */
    u8 textFlags;                   /* 0x27 UI_TEXT_FLAG_* */
} UiTextElement;
SYSTEM_DATA_ASSERT_SIZE(UiTextElement, UI_TEXT_ELEMENT_SIZE);

/* Kind 4. */
typedef struct UiChildListElement {
    UiElement header;               /* 0x00 */
    struct UiList *childList;       /* 0x14 the UiList_Create object (ui_list.h; UiElementRuntime.c:158) */
} UiChildListElement;
SYSTEM_DATA_ASSERT_SIZE(UiChildListElement, UI_CHILD_LIST_ELEMENT_SIZE);

/*
 * Element storage: UI object + 0x24. 0x20 is a bound, not a proven size:
 * the object's next field, the render context at object + 0x44, starts
 * there (UiObj.renderContext in ui_object.h; UiObj_RenderWithContext.c:95).
 */
typedef struct UiElementStorage {
    UiLayoutHeader *layout;         /* 0x00 UiElementRuntime.c:257; UiElement_GetLayoutRelativeX.c:5 */
    UiElement **elements;           /* 0x04 the allocated block (UiElementRuntime.c:263); freed UiElementRuntime.c:358-359 */
    u32 elementCount;               /* 0x08 UiElementRuntime.c:258; UiElement_FindById.c:16 */
    u32 resource;                   /* 0x0c the UI resource (UiElementRuntime.c:268, UiElements_UpdateImageTextureBindings.c:24) */
    u8 cellRowCount;                /* 0x10 kind-4 cell storage: rows (UiElementRuntime.c:173); text buffer size (UiText_InitElementData.c:9) */
    u8 cellColumnCount;             /* 0x11 columns (UiElementRuntime.c:174); UiText_InitElementData.c:9 */
    u8 currentCellIndex;            /* 0x12 cell being drawn (UiList_DrawItems.c:51); selects the text buffer slot */
                                    /*      (UiText_GetBufferAddress.c:9) and texture upload (UiElementRuntime.c:114) */
    s8 textBufferSlotBlockCount;    /* 0x13 64-byte blocks per text buffer slot (UiText_InitElementData.c:9); */
                                    /*      UiElements_SetTextBufferSlotBlockCount.c:5, 0x18 at object init (UiObj_InitRecord.c:37) */
    u32 unk_14;                     /* 0x14 layout unk_01 << 15 (UiElementRuntime.c:267) */
    s32 capturedDrawDepth;          /* 0x18 UiElementRuntime.c:448; 0xffff before a list draw (UiList_DrawItems.c:52) */
    union {
        u32 flagsWord;              /* 0x1c read and written whole (UiElementRuntime.c:172, :178; UiImage_InitFromDescriptor.c:42) */
        struct {
            u32 drawElements : 1;   /* bit 0: set at build (UiElementRuntime.c:266), cleared for cell storages (:178); */
                                    /*      UiObj_RenderWithContext.c:93 */
            u32 perCellTextBuffers : 1; /* bit 1: kind-4 cell storage (UiElementRuntime.c:172); UiText_InitElementData.c:8, */
                                    /*      UiText_GetBufferAddress.c:6 */
            u32 imageOffsetUpdatesEnabled : 1; /* bit 2: an image has offset mode (UiImage_InitFromDescriptor.c:41-42); cleared at */
                                    /*      build (UiElementRuntime.c:269); UiObj_UpdateTreesAndReleasePending.c:31 */
            u32 textBufferHeap8Requested : 1; /* bit 3: UiElements_SetTextBufferHeap8Requested.c:11; UiText_RebuildBuffer.c:24 */
            u32 listRowTextYOffset : 8; /* bits 4-11: UiElements_SetListRowTextYOffset.c:5; read signed per cell */
                                    /*      (UiList_DrawItems.c:72); cleared UiElements_RestoreEnabledFlags.c:6 */
            u32 unk_1c_12 : 20;     /* bits 12-31 */
        };
        struct {                    /* listRowTextYOffset read signed (UiList_DrawItems.c:72) */
            u32 : 4;
            s32 listRowTextYOffsetSigned : 8;
        };
    };
} UiElementStorage;
SYSTEM_DATA_ASSERT_SIZE(UiElementStorage, UI_ELEMENT_STORAGE_SIZE);

#endif
