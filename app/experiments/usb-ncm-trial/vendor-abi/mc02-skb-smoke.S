
.set noreorder
.text
.globl _start
_start:
    la $s1, skb
    la $t0, payload
    sw $t0, 156($s1)
    sw $t0, 164($s1)
    sw $t0, 168($s1)
    li $t1, 1
    sw $t1, 176($s1)
    la $s0, request
    move $v0, $s1
    .word 0x8c4200a8
    .word 0x8e23009c
    .word 0x02602021
    .word 0x24420002
    .word 0x24630002
    .word 0xae2200a8
    .word 0xae23009c
    .word 0xae020000
    lw $t1, 0($s0)
    addiu $t2, $t0, 2
    xor $t1, $t1, $t2
    lw $t3, 156($s1)
    xor $t3, $t3, $t2
    or $t1, $t1, $t3
    sltu $t4, $zero, $t1

    sw $t0, 168($s1)
    li $t1, 64
    sw $t1, 76($s1)
    sw $zero, 80($s1)
    move $s2, $s1
    addiu $s0, $s0, 36
    .word 0x8e42004c
    .word 0x8e4300a8
    .word 0xae12fffc
    .word 0xae03ffdc
    lw $t2, -36($s0)
    xor $t2, $t2, $t0
    xor $t3, $v0, $t1
    or $t2, $t2, $t3
    sltu $t2, $zero, $t2
    sll $t2, $t2, 1
    or $a0, $t2, $t4
    li $v0, 4001
    syscall
.bss
.balign 8
skb:     .space 184
request: .space 52
payload: .space 128
