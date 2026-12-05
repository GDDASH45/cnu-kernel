#include <cnu/drivers/audio/audio.h>
#include <cnu/drivers/audio/hda/hda.h>

audio_status_t audio_init(void)
{
    return hda_init();
}

audio_status_t audio_shutdown(void)
{
    return hda_shutdown();
}
