#include <stdio.h>
#include <stdlib.h>
#include <sys/utsname.h>

int main(void)
{
    struct utsname data = {0};
    int result = uname(&data);
    if (result == -1)
    {
        perror("uname");
        return EXIT_FAILURE;
    }
    printf("System Name: %s\n", data.sysname);
    printf("Release: %s\n", data.release);
    printf("Architecture: %s\n", data.machine);
    printf("Version: %s\n", data.version);
    printf("Node Name: %s\n", data.nodename);

    return EXIT_SUCCESS;
}
