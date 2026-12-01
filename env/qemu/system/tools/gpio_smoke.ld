ENTRY(_start)
SECTIONS {
    . = 0x80060000;
    .text : { *(.text*) }
}
