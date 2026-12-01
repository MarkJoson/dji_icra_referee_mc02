    .set noreorder
    .text
    .globl _start

/* GPIO0 and GPIO14 are outputs.  SET must be visible through IN, then CLEAR
 * must lower GPIO14.  Emit G (or F) through the system 16550 and spin. */
_start:
    lui     $t0, 0xb804              /* GPIO physical 0x18040000 */
    li      $t1, 0x007fbffe          /* OE: GPIO0/14 output, others input */
    sw      $t1, 0($t0)
    sw      $zero, 8($t0)
    li      $t1, 0x4001
    sw      $t1, 12($t0)             /* SET GPIO0 and GPIO14 */
    lw      $t2, 4($t0)              /* IN reflects driven output pins */
    and     $t2, $t2, $t1
    bne     $t2, $t1, fail
    nop
    li      $t1, 0x4000
    sw      $t1, 16($t0)             /* CLEAR GPIO14 */
    lw      $t2, 4($t0)
    and     $t2, $t2, $t1
    bne     $t2, $zero, fail
    nop

    /* The real rm_oled_driver uses SDI=GPIO0, CLK=1, DC=2, RST=3 and
     * CS=17.  Send one 128-byte page of lit pixels over that exact bus. */
    li      $t1, 0x007dfff0          /* those five OLED pins are outputs */
    sw      $t1, 0($t0)
    li      $t1, 0x20008             /* CS/RST high, clock/DC/SDI low */
    sw      $t1, 8($t0)
    li      $t1, 8
    sw      $t1, 16($t0)             /* reset pulse */
    sw      $t1, 12($t0)
    li      $t1, 0x20000
    sw      $t1, 16($t0)             /* CS asserted */

    li      $t1, 0xb0                /* page 0, high/low column 0x10/0x02 */
    jal     oled_send_byte
    nop
    li      $t1, 0x10
    jal     oled_send_byte
    nop
    li      $t1, 0x02
    jal     oled_send_byte
    nop
    li      $t1, 4
    sw      $t1, 12($t0)             /* DC=1: data bytes */
    li      $t3, 128
oled_data:
    li      $t1, 0xff
    jal     oled_send_byte
    nop
    addiu   $t3, $t3, -1
    bnez    $t3, oled_data
    nop
    li      $t1, 0x20000
    sw      $t1, 12($t0)             /* deassert CS */

    li      $t1, 'G'
    b       emit
    nop

fail:
    li      $t1, 'F'
emit:
    lui     $t0, 0xb802              /* UART THR at physical 0x18020000 */
    sw      $t1, 0($t0)
1:  b       1b
    nop

/* Shift t1 MSB-first, sampling data on rising GPIO1.  t0 is GPIO base. */
oled_send_byte:
    li      $t2, 8
oled_bit:
    andi    $t4, $t1, 0x80
    beqz    $t4, oled_zero
    nop
    li      $t4, 1
    sw      $t4, 12($t0)
    b       oled_clock
    nop
oled_zero:
    li      $t4, 1
    sw      $t4, 16($t0)
oled_clock:
    li      $t4, 2
    sw      $t4, 12($t0)
    sw      $t4, 16($t0)
    sll     $t1, $t1, 1
    addiu   $t2, $t2, -1
    bnez    $t2, oled_bit
    nop
    jr      $ra
    nop
