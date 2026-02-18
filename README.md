# NuttX CH32V307 Port

Apache NuttX RTOS port for the WCH CH32V307 RISC-V microcontroller.

This is the first NuttX port to any WCH chip. The CH32V307 runs the QingKe V4F core at 144MHz with a non-standard PFIC interrupt controller that required significant reverse engineering.

## What's Here

This repo contains the CH32V307-specific files for integration into the Apache NuttX tree:

- `arch/risc-v/src/ch32v307/` — Chip-level drivers (PFIC, clock, UART, timer, startup)
- `arch/risc-v/include/ch32v307/` — Chip-level headers (IRQ definitions)
- `boards/risc-v/ch32v307/ch32v307-evt/` — Board support for CH32V307-EVT

## Key Technical Challenges Solved

- **PFIC interrupt controller** — Not PLIC, not CLIC, not NVIC. Custom driver required.
- **MPIE clearing behavior** — mret re-enables interrupts before context switch completes; trampoline fix in startup assembly.
- **Undocumented CSR 0x800 (GINTENR)** — Global interrupt enable not in any RISC-V spec.
- **D8C PLL remapping** — PLL multiplier lookup table completely different on D8C variants.
- **ecall preemption** — INESTEN bit must be cleared to prevent re-entrant exception handlers.

## Hardware

- **MCU:** WCH CH32V307VCT6 (QingKe V4F, RV32IMAFCX, 144MHz)
- **Board:** CH32V307-EVT
- **Flash:** 256KB (or 128KB with extended SRAM mode)
- **SRAM:** 64KB (or up to 192KB in extended mode)

## Usage

These files are designed to be placed into an Apache NuttX source tree:
```
cp -r arch/risc-v/src/ch32v307 <nuttx>/arch/risc-v/src/
cp -r arch/risc-v/include/ch32v307 <nuttx>/arch/risc-v/include/
cp -r boards/risc-v/ch32v307 <nuttx>/boards/risc-v/
```

Then configure and build:
```
cd <nuttx>
tools/configure.sh ch32v307-evt:nsh
make
```

## Blog Post

Detailed write-up of the porting process: https://rvembedded.com/blog_post/3/

## Author

Armstrong Subero — [rv-embedded.com](https://rvembedded.com)

## License

Apache 2.0 (consistent with Apache NuttX)
