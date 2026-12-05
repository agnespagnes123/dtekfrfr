time2string:
    PUSH ra               # 1. Save return address on stack (since we will call 'jal hexasc')
    PUSH s0               # 2. Save s-registers on stack according to calling conventions
    PUSH s1

    mv   s0, a0           # 3. Move target memory address to s0 (protecting a0 from being overwritten)
    mv   s1, a1           # 4. Move time value to s1 for safe storage

    # --- Digit 1: Tenths of minutes (bits 15..12) ---
    srli a0, s1, 12       # 5. Shift right logical by 12 bits to isolate top nibble
    andi a0, a0, 0xf      # 6. Mask to keep only the 4 bits
    jal  hexasc           # 7. Convert digit to ASCII
    sb   a0, 0(s0)        # 8. Store Byte: Save ASCII char at address s0 + 0 bytes

    # --- Digit 2: Minutes (bits 11..8) ---
    srli a0, s1, 8        # 9. Shift right by 8 bits
    andi a0, a0, 0xf
    jal  hexasc
    sb   a0, 1(s0)        # 10. Store at address s0 + 1 byte

    # --- Character 3: Colon ':' ---
    li   t0, 0x3A         # 11. Load ASCII code for ':' (0x3A)
    sb   t0, 2(s0)        # 12. Store at address s0 + 2 bytes

    # --- Digit 4: Tenths of seconds (bits 7..4) ---
    srli a0, s1, 4        # 13. Shift right by 4 bits
    andi a0, a0, 0xf
    jal  hexasc
    sb   a0, 3(s0)        # 14. Store at address s0 + 3 bytes

    # --- Digit 5: Seconds (bits 3..0) ---
    mv   a0, s1           # 15. No shift needed for lowest nibble
    andi a0, a0, 0xf
    jal  hexasc
    sb   a0, 4(s0)        # 15. Store at address s0 + 4 bytes

    # --- Character 6: Null-byte '\0' ---
    li   t0, 0x00         # 17. Load string terminator 0x00
    sb   t0, 5(s0)        # 18. Store at address s0 + 5 bytes

    POP  s1               # 19. Restore registers from stack in reverse order (LIFO)
    POP  s0
    POP  ra
    ret                   # 20. Return to caller