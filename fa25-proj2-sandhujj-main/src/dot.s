.globl dot

.text
# =======================================================
# FUNCTION: Dot product of 2 int arrays
# Arguments:
#   a0 (int*) is the pointer to the start of arr0
#   a1 (int*) is the pointer to the start of arr1
#   a2 (int)  is the number of elements to use
#   a3 (int)  is the stride of arr0
#   a4 (int)  is the stride of arr1
# Returns:
#   a0 (int)  is the dot product of arr0 and arr1
# Exceptions:
#   - If the number of elements to use is less than 1,
#     this function terminates the program with error code 36
#   - If the stride of either array is less than 1,
#     this function terminates the program with error code 37
# =======================================================
dot:
    slti t0, a2, 1
    bne  t0, zero, dot_e36
    slti t0, a3, 1
    bne  t0, zero, dot_e37
    slti t0, a4, 1
    bne  t0, zero, dot_e37

    slli a3, a3, 2
    slli a4, a4, 2
    li   t1, 0

dot_loop:
    beq  a2, zero, dot_done
    lw   t2, 0(a0)
    lw   t3, 0(a1)
    mul  t2, t2, t3
    add  t1, t1, t2
    add  a0, a0, a3
    add  a1, a1, a4
    addi a2, a2, -1
    j    dot_loop

dot_done:
    mv   a0, t1
    jr   ra

dot_e36:
    li   a0, 36
    j    exit

dot_e37:
    li   a0, 37
    j    exit
