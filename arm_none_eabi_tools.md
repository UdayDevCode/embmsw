The ELF file holds sections, symbols, addresses and debug info. The BIN file is only the raw bytes to be flashed, with none of that. So do most of your investigation on the ELF, using the tools that come with `arm-none-eabi-gcc`.

```sh
ELF=build/app-stm32f407.elf

arm-none-eabi-size -A $ELF                  # size and address of each section
arm-none-eabi-readelf -h $ELF               # file header, entry point
arm-none-eabi-readelf -S $ELF               # section table
arm-none-eabi-readelf -l $ELF               # load segments
arm-none-eabi-objdump -h $ELF               # sections with VMA and LMA
arm-none-eabi-nm -n -S $ELF                 # symbols sorted by address, with sizes
arm-none-eabi-nm --size-sort -S $ELF        # find what takes the most space
arm-none-eabi-objdump -d -S $ELF > app.lst  # disassembly mixed with C source
arm-none-eabi-addr2line -f -e $ELF 0x08000100  # address to function and line
```

For the BIN file:

```sh
arm-none-eabi-objcopy -O binary $ELF build/app.bin
xxd -e -g4 build/app.bin | head             # view as 32-bit words
arm-none-eabi-objdump -D -b binary -marm -Mforce-thumb \
    --adjust-vma=0x08000000 build/app.bin   # raw disassembly
```

In the BIN, the first word is the initial stack pointer (`0x20020000` with our linker script). The second is the address of `Reset_Handler`, with the lowest bit set to indicate Thumb mode.

What to look for in the sections:

| Section | Contents | Location |
|---|---|---|
| `.isr_vector` | vector table | flash, at `0x08000000` |
| `.text` | code and constants (in our script) | flash |
| `.data` | initialized variables | runs in RAM, stored in flash |
| `.bss` | zero-initialized variables | RAM only |

VMA is where a section lives while the program runs, and LMA is where it is loaded. They differ for `.data`, which the startup code copies from flash to RAM.

A **map file** is also very useful, as it shows which object file contributed each piece. Add `-Wl,-Map=build/app.map` to `LDFLAGS` and rebuild.