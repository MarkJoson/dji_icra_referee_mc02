  .set noreorder
  .set noat
  .section .text.start,"ax",@progbits
  .globl __start
  .ent __start
__start:
  move   $fp, $zero
  lui    $gp, %hi(_gp)
  addiu  $gp, $gp, %lo(_gp)
  la     $t0, stderr
  lw     $t1, 0($t0)
  la     $t2, __gold_bss
  sw     $t1, 0x44($t2)
  la     $t0, stdout
  lw     $t1, 0($t0)
  sw     $t1, 0x48($t2)
  lw     $a0, 0($sp)
  addiu  $a1, $sp, 4
  jal    sigbus_install
  nop
  la     $t2, __gold_bss
  lui    $t1, 0x140
  ori    $t1, $t1, 0x8e48
  addu   $t2, $t2, $t1
  lw     $a1, 0($t2)
  la     $a0, 8f
  jal    dbgv
  nop
  lui    $t0, 0x4a
  ori    $t0, $t0, 0x8dd6
  lbu    $a1, 0($t0)
  la     $a0, 9f
  jal    dbgv
  nop
  jal    main
  nop
  move   $a0, $v0
  jal    exit
  nop
  .end __start

  .section .rodata
8: .asciz "boot@slot"

  .section .rodata
9: .asciz "boot@md"
