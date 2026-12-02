#ifndef PORT_IO_GUARD_H
#define PORT_IO_GUARD_H
/* 1 if the fault was an I/O access, now performed (io_guard.c) */
int io_guard_handle(void *fault_address, void *context);
#endif
