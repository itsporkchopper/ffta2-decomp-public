#ifndef FFTA2_ASSERT_SIZE_H
#define FFTA2_ASSERT_SIZE_H

/* Compile-time check that a record type has its table stride. */
#define SYSTEM_DATA_ASSERT_SIZE(type, size) \
    typedef char type##_SizeCheck[(sizeof(type) == (size)) ? 1 : -1]

#endif
