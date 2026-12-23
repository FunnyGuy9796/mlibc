.text
.global _start
_start:
	xor %ebp, %ebp
	mov %rsp, %rdi
	lea main(%rip), %rsi
	and $-16, %rsp
	call __mlibc_entry
	ud2
.section .note.GNU-stack,"",@progbits
