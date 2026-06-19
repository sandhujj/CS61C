.globl write_matrix

.text
# ==============================================================================
# FUNCTION: Writes a matrix of integers into a binary file
# FILE FORMAT:
#   The first 8 bytes of the file will be two 4 byte ints representing the
#   numbers of rows and columns respectively. Every 4 bytes thereafter is an
#   element of the matrix in row-major order.
# Arguments:
#   a0 (char*) is the pointer to string representing the filename
#   a1 (int*)  is the pointer to the start of the matrix in memory
#   a2 (int)   is the number of rows in the matrix
#   a3 (int)   is the number of columns in the matrix
# Returns:
#   None
# Exceptions:
#   - If you receive an fopen error or eof,
#     this function terminates the program with error code 27
#   - If you receive an fclose error or eof,
#     this function terminates the program with error code 28
#   - If you receive an fwrite error or eof,
#     this function terminates the program with error code 30
# ==============================================================================
write_matrix:
    addi sp, sp, -40
    sw ra, 36(sp)
    sw s0, 32(sp)
    sw s1, 28(sp)
    sw s2, 24(sp)
    sw s3, 20(sp)
    sw s4, 16(sp)

    mv s1, a1
    mv s2, a2
    mv s3, a3

    li a1, 1
    call fopen
    blt a0, x0, wm_fopen
    mv s0, a0

    sw s2, 0(sp)
    sw s3, 4(sp)
    mv a0, s0
    addi a1, sp, 0
    li a2, 2
    li a3, 4
    call fwrite
    li s4, 2
    bne a0, s4, wm_fwrite

    mul s4, s2, s3
    mv a0, s0
    mv a1, s1
    mv a2, s4
    li a3, 4
    call fwrite
    bne a0, s4, wm_fwrite

    mv a0, s0
    call fclose
    bnez a0, wm_fclose

    lw s4, 16(sp)
    lw s3, 20(sp)
    lw s2, 24(sp)
    lw s1, 28(sp)
    lw s0, 32(sp)
    lw ra, 36(sp)
    addi sp, sp, 40
    jr ra

wm_fopen:
    li a0, 27
    j exit
wm_fclose:
    li a0, 28
    j exit
wm_fwrite:
    li a0, 30
    j exit
