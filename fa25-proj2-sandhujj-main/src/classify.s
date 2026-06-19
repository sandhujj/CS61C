.globl classify

.text
# =====================================
# COMMAND LINE ARGUMENTS
# =====================================
# Args:
#   a0 (int)        argc
#   a1 (char**)     argv
#   a1[1] (char*)   pointer to the filepath string of m0
#   a1[2] (char*)   pointer to the filepath string of m1
#   a1[3] (char*)   pointer to the filepath string of input matrix
#   a1[4] (char*)   pointer to the filepath string of output file
#   a2 (int)        silent mode, if this is 1, you should not print
#                   anything. Otherwise, you should print the
#                   classification and a newline.
# Returns:
#   a0 (int)        Classification
# Exceptions:
#   - If there are an incorrect number of command line args,
#     this function terminates the program with exit code 31
#   - If malloc fails, this function terminates the program with exit code 26
#
# Usage:
#   main.s <M0_PATH> <M1_PATH> <INPUT_PATH> <OUTPUT_PATH>
classify:
    li t0, 5
    bne a0, t0, cls_e31

    addi sp, sp, -80
    sw ra, 76(sp)
    sw s0, 72(sp)
    sw s1, 68(sp)
    sw s2, 64(sp)
    sw s3, 60(sp)
    sw s4, 56(sp)
    sw s5, 52(sp)
    sw s6, 48(sp)
    sw s7, 44(sp)
    sw s8, 40(sp)
    sw s9, 36(sp)
    sw s10, 32(sp)
    sw s11, 28(sp)

    mv s0, a1
    mv s1, a2

    lw a0, 4(s0)
    addi a1, sp, 0
    addi a2, sp, 4
    call read_matrix
    mv s2, a0
    lw s3, 0(sp)
    lw s4, 4(sp)

    lw a0, 8(s0)
    addi a1, sp, 8
    addi a2, sp, 12
    call read_matrix
    mv s5, a0
    lw s6, 8(sp)
    lw s7, 12(sp)

    lw a0, 12(s0)
    addi a1, sp, 16
    addi a2, sp, 20
    call read_matrix
    mv s8, a0
    lw s9, 16(sp)
    lw s10, 20(sp)

    mul t0, s3, s10
    slli a0, t0, 2
    call malloc
    beqz a0, cls_e26
    mv s11, a0

    mv a0, s2
    mv a1, s3
    mv a2, s4
    mv a3, s8
    mv a4, s9
    mv a5, s10
    mv a6, s11
    call matmul

    mul t0, s3, s10
    mv a0, s11
    mv a1, t0
    call relu

    mul t0, s6, s10
    slli a0, t0, 2
    call malloc
    beqz a0, cls_e26
    mv s4, a0

    mv a0, s5
    mv a1, s6
    mv a2, s7
    mv a3, s11
    mv a4, s3
    mv a5, s10
    mv a6, s4
    call matmul

    lw a0, 16(s0)
    mv a1, s4
    mv a2, s6
    mv a3, s10
    call write_matrix

    mul t0, s6, s10
    mv a0, s4
    mv a1, t0
    call argmax
    mv s7, a0

    bnez s1, cls_skip_print
    mv a0, s7
    call print_int
    li a0, '\n'
    call print_char
cls_skip_print:

    mv a0, s4
    call free
    mv a0, s11
    call free
    mv a0, s8
    call free
    mv a0, s5
    call free
    mv a0, s2
    call free

    mv a0, s7
    lw s11, 28(sp)
    lw s10, 32(sp)
    lw s9, 36(sp)
    lw s8, 40(sp)
    lw s7, 44(sp)
    lw s6, 48(sp)
    lw s5, 52(sp)
    lw s4, 56(sp)
    lw s3, 60(sp)
    lw s2, 64(sp)
    lw s1, 68(sp)
    lw s0, 72(sp)
    lw ra, 76(sp)
    addi sp, sp, 80
    jr ra

cls_e31:
    li a0, 31
    j exit

cls_e26:
    li a0, 26
    j exit