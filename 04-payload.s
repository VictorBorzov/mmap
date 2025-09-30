        .globl _start
        .type _start @function

        .section .text
        .equ SYS_WRITE, 1
        .equ SYS_EXIT, 0x3c
_start:
        # Write syscall
        movq $SYS_WRITE, %rax
        movq $1, %rdi
        lea hellofmt(%rip), %rsi
        movq $LEN, %rdx
        syscall

        ret
        
        # For raw binary only single section can be preserved
        # So, no data sections
hellofmt:
        .string "Hello, World!\n"
        .equ LEN, . - hellofmt
