analyze:
    li   s0, 0x30         # 1. Starting value: 0x30 is the ASCII code for character '0'
loop:
    mv   a0, s0           # 2. Copy character to a0 (argument register for system call)
    li   a7, 11           # 3. System call 11 = print character
    ecall                 # 4. Execute system call (prints character in Run I/O)

    addi s0, s0, 3        # 5. Increment character value by 3 (gives every third char: '0', '3', '6'...)
    
    li   t0, 0x5d         # 6. Stop value: 'Z' is 0x5A. Next step after 'Z' is 0x5A + 3 = 0x5D (']')
    bne  s0, t0, loop     # 7. If s0 has not reached 0x5D yet, loop back

stop:
    j    stop             # 8. Infinite loop when program finishes