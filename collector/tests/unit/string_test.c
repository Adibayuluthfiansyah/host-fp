#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "domain/status.h"

static HostFpStatus copy_text(char *destination, size_t capacity, const char *source)
{
    if (destination == NULL || source == NULL || capacity == 0)
    {
        return HOST_FP_INVALID_ARGUMENT;
    }
    int written = snprintf(destination, capacity, "%s", source);
    if (written < 0)
    {
        return HOST_FP_INTERNAL_ERROR;
    }
    if ((size_t)written >= capacity)
    {
        destination[0] = '\0';
        return HOST_FP_NOT_AVAILABLE;
    }
    return HOST_FP_OK;
}

int main(void)
{
    char destination[16] = {0};
    HostFpStatus result = copy_text(destination, sizeof(destination), "Example Linux");

    printf("Result: %s \n ", host_fp_status_to_string(result));
    printf("Data :  %s \n", destination);
    return EXIT_SUCCESS;
}
