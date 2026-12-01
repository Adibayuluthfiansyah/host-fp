#include "domain/status.h"

const char *host_fp_status_to_string(HostFpStatus status)
{
    switch (status)
    {
    case HOST_FP_OK:
        return "Success";
    case HOST_FP_INVALID_ARGUMENT:
        return "Invalid Argument";
    case HOST_FP_ACCESS_DENIED:
        return "Access Denied";
    case HOST_FP_NOT_AVAILABLE:
        return "Not Available";
    case HOST_FP_UNSUPPORTED:
        return "Unsupported";
    case HOST_FP_INTERNAL_ERROR:
        return "Internal Error";
    default:
        return "Unknown Status";
    }
}
