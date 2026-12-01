#ifndef HOST_FP_STATUS_H
#define HOST_FP_STATUS_H

typedef enum
{
    HOST_FP_OK = 0,
    HOST_FP_INVALID_ARGUMENT = 1,
    HOST_FP_ACCESS_DENIED = 2,
    HOST_FP_NOT_AVAILABLE = 3,
    HOST_FP_UNSUPPORTED = 4,
    HOST_FP_INTERNAL_ERROR = 5,
} HostFpStatus;
const char *host_fp_status_to_string(HostFpStatus status);
#endif
