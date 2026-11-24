; DC_WaitWriteBufferEmpty-style CP15 routine: hand-written assembly in the
; original (NitroSDK), kept as assembly here.
    .text
    .global func_02007ba0
    .arm
func_02007ba0:
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4
    bx lr
