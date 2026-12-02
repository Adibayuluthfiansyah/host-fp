#include "application/collect_system.h"
#include "domain/status.h"
#include "domain/system_info.h"
#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static void print_banner(void) { printf(" HOST-FP \n"); }

int main(void)
{
    SystemInfo info = {0};

    HostFpStatus status = collect_system(&info);
    if (status != HOST_FP_OK)
    {
        fprintf(stderr, "Error collecting system information: %s\n",
                host_fp_status_to_string(status));
        return EXIT_FAILURE;
    }
    const char *message = host_fp_status_to_string(status);
    print_banner();
    printf("Status Code : %d\n", (int)status);
    printf("Status Message : %s\n", message);
    printf("OS Name: %s\n", info.os_name);
    printf("Architecture: %s\n", info.architecture);
    printf("CPU Cores: %" PRIu32 "\n", info.cpu_cores);
    printf("Memory (MB): %" PRIu64 "\n", info.memory_mb);
    return EXIT_SUCCESS;
}
