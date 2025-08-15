.code

jump_fcontext PROC EXPORT FRAME
    .endprolog

    lea rsp, [rsp-0118h]
    mov [rcx], rsp

    movaps  [rsp], xmm6
    movaps  [rsp+010h], xmm7
    movaps  [rsp+020h], xmm8
    movaps  [rsp+030h], xmm9
    movaps  [rsp+040h], xmm10
    movaps  [rsp+050h], xmm11
    movaps  [rsp+060h], xmm12
    movaps  [rsp+070h], xmm13
    movaps  [rsp+080h], xmm14
    movaps  [rsp+090h], xmm15
    stmxcsr  [rsp+0a0h]
    fnstcw  [rsp+0a4h]


    mov [rsp+0d0h], r12
    mov [rsp+0d8h], r13
    mov [rsp+0e0h], r14
    mov [rsp+0e8h], r15
    mov [rsp+0f0h], rdi
    mov [rsp+0f8h], rsi
    mov [rsp+0100h], rbx
    mov [rsp+0108h], rbp

    mov  rsp, rdx

    movaps  xmm6, [rsp]
    movaps  xmm7, [rsp+010h]
    movaps  xmm8, [rsp+020h]
    movaps  xmm9, [rsp+030h]
    movaps  xmm10, [rsp+040h]
    movaps  xmm11, [rsp+050h]
    movaps  xmm12, [rsp+060h]
    movaps  xmm13, [rsp+070h]
    movaps  xmm14, [rsp+080h]
    movaps  xmm15, [rsp+090h]
    ldmxcsr  [rsp+0a0h]
    fldcw   [rsp+0a4h]


    mov r12, [rsp+0d0h]
    mov r13, [rsp+0d8h]
    mov r14, [rsp+0e0h]
    mov r15, [rsp+0e8h]
    mov rdi, [rsp+0f0h]
    mov rsi, [rsp+0f8h]
    mov rbx, [rsp+0100h]
    mov rbp, [rsp+0108h]

    lea rsp, [rsp+0118h]

    ret

jump_fcontext ENDP
END