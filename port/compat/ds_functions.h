/* The function table's entry (tools/native/functions.py writes the table). */
#ifndef DS_FUNCTIONS_H
#define DS_FUNCTIONS_H

struct khdays_ds_function {
    unsigned int address; /* the DS address, bit 0 set for Thumb */
    int module;           /* -1 main, -2 ITCM, -3 DTCM, else the overlay id */
    unsigned int size;
    khdays_function_pointer native; /* 0: no native function yet */
    const char *name;
};
extern const struct khdays_ds_function khdays_ds_functions[];
extern const unsigned int khdays_ds_function_count;

#endif
