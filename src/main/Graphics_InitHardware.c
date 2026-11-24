extern void Graphics_InitMemoryAndTransferQueues(void);
extern void Graphics_InitDisplayState(void);

void Graphics_InitHardware(void)
{
    Graphics_InitMemoryAndTransferQueues();
    Graphics_InitDisplayState();
}
