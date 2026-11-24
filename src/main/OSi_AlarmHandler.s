; OSi_AlarmHandler: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern OSi_ArrangeTimer
    .global OSi_AlarmHandler
    .type OSi_AlarmHandler, @function
    .arm
OSi_AlarmHandler:
    stmfd sp!, {r0, lr}
    bl OSi_ArrangeTimer
    ldmfd sp!, {r0, lr}
    bx lr
    .size OSi_AlarmHandler, .-OSi_AlarmHandler
