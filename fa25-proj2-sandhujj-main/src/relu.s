.globl relu

.text
# ==============================================================================
# FUNCTION: Performs an inplace element-wise ReLU on an array of ints
# Arguments:
#   a0 (int*) is the pointer to the array
#   a1 (int)  is the # of elements in the array
# Returns:
#   None
# Exceptions:
#   - If the length of the array is less than 1,
#     this function terminates the program with error code 36
# ==============================================================================
relu:
    li t0, 1
    blt a1, t0, relu_error

    mv t0, a0
    mv t1, a1

loop_start:
    beq t1, zero, loop_end
    lw t2, 0(t0)
    blt t2, zero, make_zero
    j loop_continue

make_zero:
    sw zero, 0(t0)

loop_continue:
    addi t0, t0, 4
    addi t1, t1, -1
    j loop_start

loop_end:
    jr ra

relu_error:
    li a0, 36
    j exit