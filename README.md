# CNU Kernel

CNU (Cookie is not Unix) is an x86_64 kernel loaded by GRUB using the
Multiboot 1 protocol.

## Current bring-up target

- GRUB Multiboot 1 entry
- 32-bit protected-mode bootstrap
- 4 GiB identity map using 2 MiB pages
- Transition to x86_64 long mode
- Freestanding C kernel entry
- VGA text output
- Multiboot 1 RGB framebuffer discovery and basic pixel operations

The boot header requests a 1024x768x32 RGB framebuffer. The framebuffer
driver currently supports 32-bit RGB layouts and provides clear and
single-pixel drawing operations. It rejects framebuffers outside the
bootstrap identity map.

## Build dependencies

On Ubuntu, install the required build and boot-image tools:

```sh
sudo apt install build-essential binutils grub-pc-bin grub-common xorriso qemu-system-x86
```

Build and validate the kernel:

```sh
make
make check
```

Create a bootable ISO and run it in QEMU:

```sh
make iso
make run
```

The current page tables identity-map the first 4 GiB with 2 MiB pages.
This is an early bring-up mapping, not the final memory-management design.
