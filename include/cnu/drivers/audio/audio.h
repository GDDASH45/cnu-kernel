#ifndef CNU_DRIVERS_AUDIO_AUDIO_H
#define CNU_DRIVERS_AUDIO_AUDIO_H

#include <stdint.h>

typedef enum {
    AUDIO_OK = 0,
    AUDIO_INVALID,
    AUDIO_UNSUPPORTED,
    AUDIO_NO_DEVICE,
    AUDIO_NO_MEMORY,
    AUDIO_TIMEOUT,
    AUDIO_FAILED
} audio_status_t;

audio_status_t audio_init(void);
audio_status_t audio_shutdown(void);

#endif
