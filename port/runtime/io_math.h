#ifndef PORT_IO_MATH_H
#define PORT_IO_MATH_H
#include "khdays_references.h"
int io_math_owns(khdays_ref a);
unsigned int io_math_load(khdays_ref a, unsigned int size);
void io_math_store(khdays_ref a, unsigned int size, unsigned int value);
#endif
