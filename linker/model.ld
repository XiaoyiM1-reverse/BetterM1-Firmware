/* Offline ELF fixture, not a verified camera memory map. */
ENTRY(_start)
PHDRS {
  code PT_LOAD FLAGS(5);
  data PT_LOAD FLAGS(6);
}
SECTIONS {
  .vectors 0 : { KEEP(*(.vectors)) } :code
  .text 0x2000 : { *(.text .text.*) *(.rodata .rodata.*) } :code
  . = ALIGN(0x1000);
  .data : { *(.data .data.*) } :data
  .bss (NOLOAD) : {
    . = ALIGN(4);
    __bss_start = .;
    *(.bss .bss.* COMMON)
    . = ALIGN(8);
    __bss_end = .;
    . += 4096;
    __stack_top = .;
  } :data
  ASSERT(_start == 0 && SIZEOF(.vectors) == 32, "invalid ARM vectors")
  ASSERT(__stack_top <= 0x100000, "offline memory budget exceeded")
}
