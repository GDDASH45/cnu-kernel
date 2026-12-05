#ifndef CNU_DRIVERS_AUDIO_HDA_HDA_H
#define CNU_DRIVERS_AUDIO_HDA_H

#include <cnu/drivers/audio/audio.h>
#include <stdint.h>

#define HDA_PCI_CLASS       0x04
#define HDA_PCI_SUBCLASS    0x03

int hda_matches_pci(uint8_t class_code, uint8_t subclass);
audio_status_t hda_init(void);
audio_status_t hda_shutdown(void);

#endif
