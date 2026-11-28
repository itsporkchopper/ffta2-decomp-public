#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 p0[0x1c];
    void *imageGroupWindow;
    void *menuWindow;
    void *imageControlWindow;
    void *binaryChoiceWindow;
    void *languageChoiceWindow;
    u8 p30[0xec - 0x30];
    s32 menuSelectionIndex;
    s32 binaryChoiceIndex;
    s32 languageChoiceIndex;
    s32 wf8;
    s32 wfc;
    s32 w100;
    s32 w104;
    s32 w108;
    void *soundPlayer;
    u8 p110[0x140 - 0x110];
    s32 timeoutCounter;
} TitleContextAccess;

typedef struct {
    u32 pad[3];
    void (*callback)(int);
} TitleSceneCallbackAccess;

extern TitleContextAccess *gTitle;


extern void Title_Initialize(TitleSceneCallbackAccess *a);
extern void NNS_SndSetMasterVolume(u32);
extern void GXx_SetMasterBrightness_(u32, u32);
extern void Task_SetPreCallback(TitleSceneCallbackAccess *a, void *f);
extern void Title_SkipInitialEffects(void);
extern void Graphics_RequestScreenFadeFromFlags(u32, u32, u32);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
extern s32 System_ProbeAndGetBackupInitializationResult(void);
extern void SaveMenu_ShowTerminalMessage(TitleSceneCallbackAccess *a, u32 b);
extern s32 Title_ShouldPlayInitialEffects(void);
extern s32 Title_StartEffectSequenceAndWait(TitleSceneCallbackAccess *a, u32 b, u32 c, s32 d);
extern void Efx_RequestHandleRelease(s32);
extern void SndPlayer_FadeVolume(void *, u32, u32);
extern void SndPlayer_Start(void *, u32);
extern void UiObj_SetVisible(void *, u32);
extern void HitRects_Unregister(u32);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void HitRects_Register(void *);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern void Sound_PlayMenuEffect(u32);
extern void Sound_PlayMenuExtEffect(u32);
extern void Pad_ClearPressed(void);
extern s32 Title_GetLanguageChoiceIndex(void);
extern void SndPlayer_Stop(void *);
extern void Title_ApplyLanguageChoice(u32);
extern void FileEntry_SetBackupActivityMarker(u32);
extern void SaveData_PausePlayTime(void);
extern void SaveData_ResumePlayTime(void);
extern s32 SaveMenu_ProbeBackupCapacity(u16 *);
extern u32 Language_GetResourceIndex(void);
extern s32 SaveMenu_WriteBackupBlocking(u32, u16 *, u8 *, u32, u32);
extern void OS_ReleaseLockID(u32);
extern void Title_SetInitialEventChoiceIndex(s32);
extern void Obj_ShowMessageAndWaitForClose(TitleSceneCallbackAccess *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern s32 Obj_RunMessagePromptAndCompareChoice(TitleSceneCallbackAccess *a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern s32 Title_CheckLinkedSavePayloads(TitleSceneCallbackAccess *a, u16 *b);
extern void SaveMenu_ReleaseWorkBufferAndBackupLock(u16 *);
extern void System_ShowAgbCartridgeCompatibilityMessageOnce(TitleSceneCallbackAccess *a, u32 b);
extern void Title_Shutdown(TitleSceneCallbackAccess *a);
extern void Title_AdvanceTimeoutCounter(void);

s32 Title_Main(TitleSceneCallbackAccess *scene)
{
    struct { u32 touchFlags; u8 cy; u8 cx; u16 buf36; u16 buf38; u8 key[5]; } w;
    s32 menuTouchConfirmIndex;
    s32 sel;
    s32 binaryTouchConfirmIndex;
    s32 languageTouchConfirmIndex;
    s32 done;
    s32 effectHandle;
    u32 binaryTouchFlags;
    u32 languageTouchFlags;
    void *inputWindow;
    s32 binaryChoiceIndex;
    s32 languageChoiceIndex;
    s32 r8;
    s32 idleIterationCount;
    u32 keys;
    s32 one;
    s32 i;
    s32 selectionBlocked;
    s32 r;

    Title_Initialize(scene);
    NNS_SndSetMasterVolume(0x7f);
    GXx_SetMasterBrightness_(0x400006c, 0);
    Task_SetPreCallback(scene, Title_AdvanceTimeoutCounter);
    sel = gTitle->menuSelectionIndex;
    binaryChoiceIndex = gTitle->binaryChoiceIndex;
    languageChoiceIndex = gTitle->languageChoiceIndex;
    menuTouchConfirmIndex = sel;
    binaryTouchConfirmIndex = binaryChoiceIndex;
    languageTouchConfirmIndex = languageChoiceIndex;
    done = 0;
    if (*(u32 *)0x027ffc20 != 0) {
        Title_SkipInitialEffects();
    }
    do {
        Graphics_RequestScreenFadeFromFlags(0x20, 0x1e, 0);
        one = 1;
        for (;;) {
            if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
            scene->callback(one);
        }
        r = System_ProbeAndGetBackupInitializationResult();
        if (r != 0 && r != 2) {
            SaveMenu_ShowTerminalMessage(scene, r == 0x400 ? 0x90a7 : 0x90ab);
        }
        if (Title_ShouldPlayInitialEffects() != 0) {
            Efx_RequestHandleRelease(Title_StartEffectSequenceAndWait(scene, 2, 1, 0));
            scene->callback(8);
            Efx_RequestHandleRelease(Title_StartEffectSequenceAndWait(scene, 4, 1, 0));
            scene->callback(8);
            Title_SkipInitialEffects();
        }
        gTitle->timeoutCounter = 0;
        SndPlayer_FadeVolume(gTitle->soundPlayer, 1, 0x64);
        SndPlayer_Start(gTitle->soundPlayer, 0);
        Efx_RequestHandleRelease(Title_StartEffectSequenceAndWait(scene, 3, 1, 0));
        gTitle->w104 = 0;
        gTitle->w108 = 0;
        UiObj_SetVisible(gTitle->imageGroupWindow, 1);
        Graphics_RequestScreenFadeFromFlags(0x10, 0x1e, 0);
        i = 0;
        one = 1;
        goto l1c;
l1b:
        gTitle->w104 = i;
        scene->callback(one);
        i++;
l1c:
        if (i <= 0x1f) goto l1b;
        effectHandle = Title_StartEffectSequenceAndWait(scene, 1, 1, 0x63);
        UiObj_SetVisible(gTitle->menuWindow, 1);
        UiObj_SetVisible(gTitle->imageControlWindow, 1);
        i = 0;
        one = 1;
        goto l2c;
l2b:
        gTitle->w108 = i;
        scene->callback(one);
        i++;
l2c:
        if (i <= 0x1f) goto l2b;
        idleIterationCount = 0;
        HitRects_Unregister(0);
        for (;;) {
            keys = Pad_GetPressed();
            w.touchFlags = Touch_GetFlags();
            inputWindow = gTitle->menuWindow;
            HitRects_Register((u8 *)inputWindow + 0x7c);
            if (w.touchFlags != 0 && Touch_GetPos(&w.cx, &w.cy) != 0) {
                if (w.touchFlags & 1) {
                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, w.cx, w.cy, 1);
                    idleIterationCount = 0;
                    if (r != -1) {
                        sel = r;
                    }
                    if (gTitle->menuSelectionIndex != sel) {
                        menuTouchConfirmIndex = -1;
                        keys = 0;
                        Sound_PlayMenuEffect(8);
                    }
                } else if (w.touchFlags & 2) {
                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, w.cx, w.cy, 1);
                    idleIterationCount = 0;
                    if (r != -1) {
                        if (r != menuTouchConfirmIndex) {
                            sel = r;
                            menuTouchConfirmIndex = r;
                            keys = idleIterationCount;
                            goto e0;
                        }
                        keys = 1;
                    }
e0:
                }
            }
            if (keys & 0x40) {
                idleIterationCount = 0;
                sel--;
                if (sel < 0) {
                    sel = 4;
                }
                Sound_PlayMenuEffect(8);
            } else if (keys & 0x80) {
                sel++;
                if (sel > 4) {
                    sel = 0;
                }
                idleIterationCount = 0;
                Sound_PlayMenuEffect(8);
            }
            gTitle->menuSelectionIndex = sel;
            selectionBlocked = 0;
            if (sel == 1 && gTitle->wfc == 0) {
                selectionBlocked = 1;
            }
            if (sel == 2 && gTitle->wf8 == 0) {
                selectionBlocked = 1;
            }
            if (sel == 3 && gTitle->w100 == 0) {
                selectionBlocked = 1;
            }
            if (keys & 1) {
                if (selectionBlocked == 0) {
                    HitRects_Unregister(0);
                    if (sel == 0) {
                        inputWindow = gTitle->binaryChoiceWindow;
                        HitRects_Register((u8 *)inputWindow + 0x7c);
                        Sound_PlayMenuEffect(1);
                        UiObj_SetVisible(gTitle->menuWindow, 0);
                        UiObj_SetVisible(gTitle->binaryChoiceWindow, 1);
                        Pad_ClearPressed();
                        scene->callback(1);
                        for (;;) {
                            keys = Pad_GetPressed();
                            binaryTouchFlags = Touch_GetFlags();
                            if (binaryTouchFlags != 0 && Touch_GetPos(&w.cx, &w.cy) != 0) {
                                if (binaryTouchFlags & 5) {
                                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, w.cx, w.cy, 1);
                                    idleIterationCount = 0;
                                    if (r != -1) {
                                        binaryChoiceIndex = r;
                                        r8 = idleIterationCount;
                                    }
                                    if (binaryTouchFlags & 4) {
                                        if (r != -1) r8 = 0; else r8 = 1;
                                    }
                                    if (gTitle->binaryChoiceIndex != binaryChoiceIndex) {
                                        binaryTouchConfirmIndex = -1;
                                        keys = 0;
                                        Sound_PlayMenuEffect(8);
                                    }
                                } else if (binaryTouchFlags & 2) {
                                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, w.cx, w.cy, 1);
                                    idleIterationCount = 0;
                                    if (r == -1) {
                                        if (r8 != 0) {
                                            keys = 2;
                                        }
                                    } else {
                                        if (r != binaryTouchConfirmIndex) {
                                            binaryChoiceIndex = r;
                                            binaryTouchConfirmIndex = r;
                                            keys = idleIterationCount;
                                            goto ep1;
                                        }
                                        keys = 1;
                                    }
ep1:
                                }
                            }
                            if (keys & 0x40) {
                                binaryChoiceIndex--;
                                if (binaryChoiceIndex < 0) {
                                    binaryChoiceIndex = 1;
                                }
                                idleIterationCount = 0;
                                Sound_PlayMenuEffect(8);
                                binaryTouchConfirmIndex = binaryChoiceIndex;
                            } else if (keys & 0x80) {
                                binaryChoiceIndex++;
                                if (binaryChoiceIndex > 1) {
                                    binaryChoiceIndex = 0;
                                }
                                idleIterationCount = 0;
                                Sound_PlayMenuEffect(8);
                                binaryTouchConfirmIndex = binaryChoiceIndex;
                            }
                            gTitle->binaryChoiceIndex = binaryChoiceIndex;
                            if (keys & 2) {
                                HitRects_Unregister(0);
                                binaryChoiceIndex = 0;
                                binaryTouchConfirmIndex = 0;
                                Sound_PlayMenuEffect(4);
                                UiObj_SetVisible(gTitle->binaryChoiceWindow, binaryChoiceIndex);
                                UiObj_SetVisible(gTitle->menuWindow, 1);
                                idleIterationCount = binaryChoiceIndex;
                                break;
                            } else if (keys & 1) {
                                done = 1;
                                Sound_PlayMenuExtEffect(0xe);
                                break;
                            } else {
                                idleIterationCount++;
                                if (gTitle->timeoutCounter < 0x1824 || idleIterationCount <= 0x1e) {
                                    scene->callback(1);
                                    continue;
                                }
                                break;
                            }
                        }
                    } else if (sel == 4) {
                        inputWindow = gTitle->languageChoiceWindow;
                        HitRects_Register((u8 *)inputWindow + 0x7c);
                        Sound_PlayMenuEffect(1);
                        UiObj_SetVisible(gTitle->menuWindow, 0);
                        UiObj_SetVisible(gTitle->languageChoiceWindow, 1);
                        Pad_ClearPressed();
                        scene->callback(1);
                        for (;;) {
                            keys = Pad_GetPressed();
                            languageTouchFlags = Touch_GetFlags();
                            if (languageTouchFlags != 0 && Touch_GetPos(&w.cx, &w.cy) != 0) {
                                if (languageTouchFlags & 5) {
                                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, w.cx, w.cy, 1);
                                    idleIterationCount = 0;
                                    if (r != -1) {
                                        languageChoiceIndex = r;
                                        r8 = idleIterationCount;
                                    }
                                    if (languageTouchFlags & 4) {
                                        if (r != -1) r8 = 0; else r8 = 1;
                                    }
                                    if (gTitle->languageChoiceIndex != languageChoiceIndex) {
                                        languageTouchConfirmIndex = -1;
                                        keys = 0;
                                        Sound_PlayMenuEffect(8);
                                    }
                                } else if (languageTouchFlags & 2) {
                                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, w.cx, w.cy, 1);
                                    idleIterationCount = 0;
                                    if (r == -1) {
                                        if (r8 != 0) {
                                            keys = 2;
                                        }
                                    } else {
                                        if (r != languageTouchConfirmIndex) {
                                            languageChoiceIndex = r;
                                            languageTouchConfirmIndex = r;
                                            keys = idleIterationCount;
                                            goto ep2;
                                        }
                                        keys = 1;
                                    }
ep2:
                                }
                            }
                            if (keys & 0x40) {
                                languageChoiceIndex--;
                                if (languageChoiceIndex < 0) {
                                    languageChoiceIndex = 2;
                                }
                                idleIterationCount = 0;
                                languageTouchConfirmIndex = languageChoiceIndex;
                                Sound_PlayMenuEffect(8);
                            } else if (keys & 0x80) {
                                languageChoiceIndex++;
                                if (languageChoiceIndex > 2) {
                                    languageChoiceIndex = 0;
                                }
                                idleIterationCount = 0;
                                languageTouchConfirmIndex = languageChoiceIndex;
                                Sound_PlayMenuEffect(8);
                            }
                            gTitle->languageChoiceIndex = languageChoiceIndex;
                            if (keys & 2) {
                                HitRects_Unregister(0);
                                languageChoiceIndex = Title_GetLanguageChoiceIndex();
                                languageTouchConfirmIndex = languageChoiceIndex;
                                Sound_PlayMenuEffect(4);
                                UiObj_SetVisible(gTitle->languageChoiceWindow, 0);
                                UiObj_SetVisible(gTitle->menuWindow, 1);
                                idleIterationCount = 0;
                                break;
                            } else if (keys & 1) {
                                done = 1;
                                Sound_PlayMenuEffect(1);
                                break;
                            } else {
                                idleIterationCount++;
                                if (gTitle->timeoutCounter < 0x1824 || idleIterationCount <= 0x1e) {
                                    scene->callback(1);
                                    continue;
                                }
                                break;
                            }
                        }
                    } else {
                        done = 1;
                        Sound_PlayMenuEffect(1);
                        goto fin;
                    }
                } else {
                    Sound_PlayMenuEffect(0xa);
                }
            }
            if (done != 0) {
                break;
            }
            idleIterationCount++;
            if (gTitle->timeoutCounter < 0x1824 || idleIterationCount <= 0x1e) {
                scene->callback(1);
                continue;
            }
            break;
        }
fin:
        HitRects_Unregister(0);
        SndPlayer_FadeVolume(gTitle->soundPlayer, 0x1e, 0);
        Graphics_RequestScreenFadeFromFlags(1, 0x1e, 0);
        one = 1;
        for (;;) {
            if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
            scene->callback(one);
        }
        Efx_RequestHandleRelease(effectHandle);
        SndPlayer_Stop(gTitle->soundPlayer);
        UiObj_SetVisible(gTitle->imageGroupWindow, 0);
        UiObj_SetVisible(gTitle->menuWindow, 0);
        UiObj_SetVisible(gTitle->imageControlWindow, 0);
        UiObj_SetVisible(gTitle->binaryChoiceWindow, 0);
        UiObj_SetVisible(gTitle->languageChoiceWindow, 0);
        scene->callback(1);
        if (done == 0) {
            sel = 6;
            done = 1;
            gTitle->menuSelectionIndex = sel;
        }
        if (done != 0) {
            if (sel == 4) {
                Title_ApplyLanguageChoice(gTitle->languageChoiceIndex);
                FileEntry_SetBackupActivityMarker(1);
                SaveData_PausePlayTime();
                r = SaveMenu_ProbeBackupCapacity(&w.buf36);
                if (r >= 0) {
                    w.key[0] = 0x4c;
                    w.key[1] = 0x41;
                    w.key[2] = 0x4e;
                    w.key[3] = 0x47;
                    w.key[4] = Language_GetResourceIndex();
                    r = SaveMenu_WriteBackupBlocking(0, &w.buf36, w.key, 5, r - 5);
                    OS_ReleaseLockID(w.buf36);
                    w.buf36 = 0;
                    if (r != 0) {
                        Graphics_RequestScreenFadeFromFlags(0x20, 0xf, 0);
                        one = 1;
                        for (;;) {
                            if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                            scene->callback(one);
                        }
                        SaveMenu_ShowTerminalMessage(scene, 0x90a7);
                    }
                } else {
                    Graphics_RequestScreenFadeFromFlags(0x20, 0xf, 0);
                    one = 1;
                    for (;;) {
                        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                        scene->callback(one);
                    }
                    SaveMenu_ShowTerminalMessage(scene, 0x90ab);
                }
                SaveData_ResumePlayTime();
                FileEntry_SetBackupActivityMarker(0);
            } else if (sel == 0) {
                Title_SetInitialEventChoiceIndex(gTitle->binaryChoiceIndex);
                if (gTitle->binaryChoiceIndex == 1) {
                    Graphics_RequestScreenFadeFromFlags(0x20, 0xf, 0);
                    one = 1;
                    for (;;) {
                        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                        scene->callback(one);
                    }
                    Obj_ShowMessageAndWaitForClose(scene, 0xcba5, 0x20, 0, 0, 0, 0);
                    Graphics_RequestScreenFadeFromFlags(0x21, 0xf, 0);
                    one = 1;
                    for (;;) {
                        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                        scene->callback(one);
                    }
                }
            } else if (sel == 2) {
                Graphics_RequestScreenFadeFromFlags(0x20, 0xf, 0);
                one = 1;
                for (;;) {
                    if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                    scene->callback(one);
                }
                Sound_PlayMenuEffect(0xb);
                if (Obj_RunMessagePromptAndCompareChoice(scene, 0xcb90, 0x20, 0, 0, 1) != 0) {
                    done = 0;
                }
                if (Title_CheckLinkedSavePayloads(scene, &w.buf38) != 0) {
                    SaveMenu_ShowTerminalMessage(scene, 0x90ab);
                }
                SaveMenu_ReleaseWorkBufferAndBackupLock(&w.buf38);
                Graphics_RequestScreenFadeFromFlags(0x21, 0xf, 0);
                one = 1;
                for (;;) {
                    if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                    scene->callback(one);
                }
            }
        }
    } while (done == 0);
    Task_SetPreCallback(scene, 0);
    if (sel == 0) {
        System_ShowAgbCartridgeCompatibilityMessageOnce(scene, 0x1e);
    }
    Title_Shutdown(scene);
    return sel;
}
