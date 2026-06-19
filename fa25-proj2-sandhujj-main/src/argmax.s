.globl argmax

.text
# =================================================================
# FUNCTION: Given a int array, return the index of the largest
#   element. If there are multiple, return the one
#   with the smallest index.
# Arguments:
#   a0 (int*) is the pointer to the start of the array
#   a1 (int)  is the # of elements in the array
# Returns:
#   a0 (int)  is the first index of the largest element
# Exceptions:
#   - If the length of the array is less than 1,
#     this function terminates the program with error code 36
# =================================================================
argmax:
    addi t0, zero, 1
    blt  a1, t0, argmax_error

    lw   t2, 0(a0)
    addi t3, zero, 0

    addi t4, zero, 1
    addi t0, a0, 4
    addi t1, a1, -1

argmax_loop:
    beq  t1, zero, argmax_done
    lw   t5, 0(t0)

    bge  t2, t5, argmax_skip
    mv   t2, t5
    mv   t3, t4

argmax_skip:
    addi t0, t0, 4
    addi t4, t4, 1
    addi t1, t1, -1
    j    argmax_loop

argmax_done:
    mv   a0, t3
    jr   ra

argmax_error:
    li   a0, 36
    j    exit