; DC_WaitWriteBufferEmpty-style CP15 routine: hand-written assembly in the
; original (NitroSDK), kept as assembly here.
    .text
    .global DC_WaitWriteBufferEmpty
    .type DC_WaitWriteBufferEmpty, @function
    .arm
DC_WaitWriteBufferEmpty:
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4
    bx lr
    .size DC_WaitWriteBufferEmpty, .-DC_WaitWriteBufferEmpty
