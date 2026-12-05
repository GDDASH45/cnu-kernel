#ifndef CNU_DRIVERS_AUDIO_HDA_REGS_H
#define CNU_DRIVERS_AUDIO_HDA_REGS_H

#include <stdint.h>

/* Intel High Definition Audio controller register offsets. */
#define HDA_REG_GCAP       0x00
#define HDA_REG_VMIN       0x02
#define HDA_REG_VMAJ       0x03
#define HDA_REG_GCTL       0x08
#define HDA_REG_STATESTS   0x0E
#define HDA_REG_INTCTL     0x20
#define HDA_REG_INTSTS     0x24
#define HDA_REG_CORBLBASE  0x40
#define HDA_REG_CORBUBASE  0x44
#define HDA_REG_CORBWP     0x48
#define HDA_REG_CORBRP     0x4A
#define HDA_REG_CORBCTL    0x4C
#define HDA_REG_CORBSTS    0x4D
#define HDA_REG_CORBSIZE   0x4E
#define HDA_REG_RIRBLBASE  0x50
#define HDA_REG_RIRBUBASE  0x54
#define HDA_REG_RIRBWP     0x58
#define HDA_REG_RINTCNT    0x5A
#define HDA_REG_RIRBCTL    0x5C
#define HDA_REG_RIRBSTS    0x5D
#define HDA_REG_RIRBSIZE   0x5E
#define HDA_REG_DPLBASE    0x70
#define HDA_REG_DPUBASE    0x74
#define HDA_REG_SD_BASE    0x80
#define HDA_REG_SD_STRIDE  0x20

#define HDA_GCTL_CRST      (1u << 0)
#define HDA_GCTL_UNSOL     (1u << 8)

#endif
