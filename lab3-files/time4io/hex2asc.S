  # hexmain.S
  # Written 2015-09-04 by F Lundevall
  # Copyright abandonded - this file is in the public domain.

	.text
	# Declare hexasc global too so it can be called from another file
	# (e.g. timetemplate.S, or the auto-grader's test harness).
	.globl hex2asc, hexasc

hex2asc:
	li	a0, 15		# test number (from 0 to 15)
	
	addi    sp,sp,-4
	sw      ra,0(sp)
	
	jal	hexasc		# call hexasc
	
	li	a7, 11	# write a0 to stdout
	ecall

	lw      ra,0(sp)
	addi    sp,sp,4
	jr      ra	

  # You can write your own code for hexasc here
  #
hexasc:
    andi    a0, a0, 0xf       # Behåll enbart de 4 lägsta bitarna (ignorera resten)
    li      t0, 10            # Ladda gränsen 10 i temporärregister t0
    blt     a0, t0, is_digit  # Om a0 < 10, hoppa till is_digit
    
    # Om värdet är 10 till 15 (A-F):
    addi    a0, a0, 0x37      # Addera 0x37 (så att 10 blir 0x41 vilket är 'A')
    ret                       #jr ra???

is_digit:
    # Om värdet är 0 till 9 (0-9):
    addi    a0, a0, 0x30      # Addera 0x30 så 0 blir 0x30 vilket är '0')
    ret                       # Eller jr ra...?