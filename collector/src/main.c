#include "domain/status.h"
#include "domain/system_info.h"
#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static void print_banner(void) { printf(" HOST-FP \n"); }

int main(void)
{
    SystemInfo info = {
        .os_name = "Example_Ubuntu", .architecture = "x86_64", .cpu_cores = 4, .memory_mb = 4086};
    HostFpStatus status = HOST_FP_ACCESS_DENIED;
    const char *message = host_fp_status_to_string(status);
    print_banner();
    printf("Status Code : %d\n", (int)status);
    printf("Status Message : %s\n", message);
    printf("OS Name: %s\n", info.os_name);
    printf("Architecture: %s\n", info.architecture);
    printf("CPU Cores: %" PRIu32 "\n", info.cpu_cores);
    printf("Memory (MB): %" PRIu64 "\n", info.memory_mb);

    printf("\nMemory Layout\n");

    printf("Struct Size: %zu bytes\n", sizeof(SystemInfo));
    printf("CPU Cores Offset: %zu bytes\n", offsetof(SystemInfo, cpu_cores));
    printf("RAM Offset: %zu bytes\n", offsetof(SystemInfo, memory_mb));
    return EXIT_SUCCESS;
}
