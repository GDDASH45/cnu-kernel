#include <cnu/drivers/audio/hda/hda.h>
#include <cnu/drivers/audio/hda/hda_regs.h>

/*
 * PCI enumeration, MMIO mapping, DMA allocation, and interrupt services
 * are not present in CNU yet. Keep the driver probe explicit until those
 * kernel facilities exist; do not touch controller registers prematurely.
 */

int hda_matches_pci(uint8_t class_code, uint8_t subclass)
{
    return class_code == HDA_PCI_CLASS &&
           subclass == HDA_PCI_SUBCLASS;
}

audio_status_t hda_init(void)
{
    return AUDIO_UNSUPPORTED;
}

audio_status_t hda_shutdown(void)
{
    return AUDIO_OK;
}
