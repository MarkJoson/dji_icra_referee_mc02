OUTPUT_FORMAT("elf32-tradbigmips")
ENTRY(_start)
SECTIONS
{
  . = BASEADDR;
  _start = BASEADDR;
  .text : { *(.data) }
}
