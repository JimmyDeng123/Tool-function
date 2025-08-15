
; standard C library function
EXTERN  _exit:PROC
.code

; generate function table entry in .pdata and unwind information in
make_fcontext PROC EXPORT FRAME
    ; .xdata for a function's structured exception handling unwind behavior
    .endprolog

    ; first arg of make_fcontext() == top of context-stack
    mov  rax, rcx

    ; shift address in RAX to lower 16 byte boundary
    ; == pointer to fcontext_t and address of context stack
    and  rax, -16

    ; reserve space for context-data on context-stack
    ; on context-function entry: (RSP -0x8) % 16 == 0
    sub  rax, 0150h

    ; third arg of make_fcontext() == address of context-function
    ; stored in RBX
    mov  [rax+0100h], r8

    ; we don't use the trunk of the context stack
    ; first arg of make_fcontext() == top of context-stack
    ; save top address of context stack as 'base'
    ; mov  [rax+0c8h], rcx
    ; second arg of make_fcontext() == size of context-stack
    ; negate stack size for LEA instruction (== subtraction)
    ; neg  rdx
    ; compute bottom address of context stack (limit)
    ; lea  rcx, [rcx+rdx]
    ; save bottom address of context stack as 'limit'
    ; mov  [rax+0c0h], rcx
    ; save address of context stack limit as 'dealloction stack'
    ; mov  [rax+0b8h], rcx
	; set fiber-storage to zero
	; xor  rcx, rcx
    ; mov  [rax+0b0h], rcx

	; save MMX control- and status-word
    stmxcsr  [rax+0a0h]
    ; save x87 control-word
    fnstcw  [rax+0a4h]

    ; compute address of transport_t
    ; lea rcx, [rax+0140h]
    ; store address of transport_t in hidden field
    ; mov [rax+0110h], rcx

    ; compute abs address of label trampoline
    lea  rcx, trampoline
    ; save address of trampoline as return-address for context-function
    ; will be entered after calling jump_fcontext() first time
    mov  [rax+0118h], rcx

    ; compute abs address of label finish
    lea  rcx, finish
    ; save address of finish as return-address for context-function in RBP
    ; will be entered after context-function returns
    mov  [rax+0108h], rcx

    ret 

trampoline:
    push rbp
    jmp rbx

finish:
    xor  rcx, rcx
    call  _exit
    hlt
make_fcontext ENDP
END