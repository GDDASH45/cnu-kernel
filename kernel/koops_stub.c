#include <stdint.h>

typedef enum {
    KOOPS_OK          = 0,
    KOOPS_INVALID     = 1,
    KOOPS_UNSUPPORTED = 2,
    KOOPS_FAILED      = 3
} koops_status_t;

koops_status_t koops_stub(void)
{
    return KOOPS_OK;
}