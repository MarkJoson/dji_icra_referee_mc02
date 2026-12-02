OUTPUT_FORMAT("elf32-tradbigmips")
ENTRY(__start)
SECTIONS
{
  . = 0x400000 + SIZEOF_HEADERS;
  .interp : { *(.interp) }
  .reginfo : { *(.reginfo) }
  .dynamic : { *(.dynamic) }
  .hash : { *(.hash) }
  .dynsym : { *(.dynsym) }
  .dynstr : { *(.dynstr) }
  .gnu.version : { *(.gnu.version) }
  .gnu.version_r : { *(.gnu.version_r) }
  .rel.dyn : { *(.rel.dyn) }
  .rel.plt : { *(.rel.plt) }
  .init : { *(.init) }
  .plt : { *(.plt) }
  .text : { *(.text.main) *(.text.start) *(.text .text.*) }
  .MIPS.stubs : { *(.MIPS.stubs) }
  .fini : { *(.fini) }
  .rodata : { __gold_rodata = .; *(.rodata .rodata.*) }
  .eh_frame : { *(.eh_frame) }
  .ctors : { __gold_data = .; *(.ctors) }
  .dtors : { *(.dtors) }
  .data : { *(.data .data.*) }
  . = ALIGN(4);
  .got.plt : { *(.got.plt) }
  .got : { *(.got) }
  .sdata : { *(.sdata .sdata.*) }
  _gp = __gold_data + 0x57b8 + 0x7fd8;
  /* __gold_bss must sit at 12 (mod 16) like golden 0x48a7bc so that
     __gold_bss+0x44 is 16-aligned and .bss matches golden 0x48a800. */
  . = ALIGN(16) + 0xC;
  .sbss (NOLOAD) : { __gold_bss = .; . = . + 0x3c; *(.sbss .sbss.*) }
  . = __gold_bss + 0x44;
  .bss (NOLOAD) : { . = . + 0x140d798; *(.bss .bss.*) *(COMMON) }
  .gnu.attributes 0 : { *(.gnu.attributes) }
  /DISCARD/ : { *(.comment) *(.pdr) *(.mdebug.abi32) }
}
