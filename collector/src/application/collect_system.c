#include <stddef.h>

#include "application/collect_system.h"

HostFpStatus collect_system(SystemInfo *out_info)
{
    if (out_info == NULL)
    {
        return HOST_FP_INVALID_ARGUMENT;
    }

    *out_info = (SystemInfo){
        .os_name = "ExampleOS",
        .architecture = "x86_64",
        .cpu_cores = 4,
        .memory_mb = 4096,
    };
    return HOST_FP_OK;
}
