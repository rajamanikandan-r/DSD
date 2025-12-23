; Name of the file :- andor.asm 
; Written for 8051 based system
; Created using Digital System Design
; Authors :- Raja Manikandan, Rajiv Gogri, Siva Prasad
ORG 1000h
Assemble:
	lcall Input
	mov  dptr, #177d
	movx a, @dptr
	mov  dptr, #100d
	movx @dptr, a
	mov  dptr, #199d
	movx a, @dptr
	mov  dptr, #101d
	movx @dptr, a
	mov  dptr, #111d
	movx a, @dptr
	mov  dptr, #122d
	movx @dptr, a
	mov  dptr, #199d
	movx a, @dptr
	mov  dptr, #123d
	movx @dptr, a
	mov  dptr, #133d
	movx a, @dptr
	mov  dptr, #144d
	movx @dptr, a

;Input Switches subroutine
	mov  dptr, #0d
	movx a, @dptr
	mov  dptr, #177d
	movx @dptr, a

;Input Switches subroutine
	mov  dptr, #1d
	movx a, @dptr
	mov  dptr, #199d
	movx @dptr, a
Simulation:
	lcall Refresh
	mov   dptr, #100d
	lcall Load
	lcall Or
	mov   dptr, #100d
	lcall Store
	lcall Refresh
	mov   dptr, #122d
	lcall Load
	lcall And
	mov   dptr, #122d
	lcall Store

;Output LED subroutine
	mov  dptr, #144d
	movx a, @dptr
	mov  dptr, #32d
	movx @dptr, a
	lcall Output

; Include the header files here ( RTI_opcodes.asm ) 