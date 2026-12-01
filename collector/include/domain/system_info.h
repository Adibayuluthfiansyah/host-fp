#ifndef HOST_FP_SYSTEM_INFO_H
#define HOST_FP_SYSTEM_INFO_H

#include <stdint.h>

typedef struct
{
    char os_name[64];
    char architecture[32];
    uint32_t cpu_cores;
    uint64_t memory_mb;
} SystemInfo;

#endif
