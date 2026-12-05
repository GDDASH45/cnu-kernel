# CNU Kernel

CNU (Cookie is not Unix) is an x86_64 kernel loaded by GRUB using the
Multiboot 1 protocol.

## Current bring-up target

- GRUB Multiboot 1 entry
- 32-bit protected-mode bootstrap
- Minimal page tables and transition to x86_64 long mode
- Freestanding C kernel entry
- VGA text-mode output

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

The kernel currently maps the first 1 GiB with 2 MiB identity-mapped pages.
This is an early bring-up mapping, not the final memory-management design.
