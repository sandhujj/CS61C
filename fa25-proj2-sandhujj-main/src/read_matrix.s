.globl read_matrix

.text
# ==============================================================================
# FUNCTION: Allocates memory and reads in a binary file as a matrix of integers
#
# FILE FORMAT:
#   The first 8 bytes are two 4 byte ints representing the # of rows and columns
#   in the matrix. Every 4 bytes afterwards is an element of the matrix in
#   row-major order.
# Arguments:
#   a0 (char*) is the pointer to string representing the filename
#   a1 (int*)  is a pointer to an integer, we will set it to the number of rows
#   a2 (int*)  is a pointer to an integer, we will set it to the number of columns
# Returns:
#   a0 (int*)  is the pointer to the matrix in memory
# Exceptions:
#   - If malloc returns an error,
#     this function terminates the program with error code 26
#   - If you receive an fopen error or eof,
#     this function terminates the program with error code 27
#   - If you receive an fclose error or eof,
#     this function terminates the program with error code 28
#   - If you receive an fread error or eof,
#     this function terminates the program with error code 29
# ==============================================================================
read_matrix:
    addi sp, sp, -24
    sw ra, 20(sp)
    sw s0, 16(sp)
    sw s1, 12(sp)
    sw s2, 8(sp)
    sw s3, 4(sp)
    sw s4, 0(sp)

    mv s1, a1
    mv s2, a2

    li a1, 0
    call fopen
    blt a0, x0, rm_fopen
    mv s0, a0

    mv a0, s0
    mv a1, s1
    li a2, 4
    call fread
    li t0, 4
    bne a0, t0, rm_fread

    mv a0, s0
    mv a1, s2
    li a2, 4
    call fread
    li t0, 4
    bne a0, t0, rm_fread

    lw t0, 0(s1)
    lw t1, 0(s2)
    mul t0, t0, t1
    slli s4, t0, 2

    mv a0, s4
    call malloc
    beqz a0, rm_malloc
    mv s3, a0

    mv a0, s0
    mv a1, s3
    mv a2, s4
    call fread
    bne a0, s4, rm_fread

    mv a0, s0
    call fclose
    bnez a0, rm_fclose

    mv a0, s3
    lw s4, 0(sp)
    lw s3, 4(sp)
    lw s2, 8(sp)
    lw s1, 12(sp)
    lw s0, 16(sp)
    lw ra, 20(sp)
    addi sp, sp, 24
    jr ra

rm_malloc:
    li a0, 26
    j exit
rm_fopen:
    li a0, 27
    j exit
rm_fclose:
    li a0, 28
    j exit
rm_fread:
    li a0, 29
    j exit
