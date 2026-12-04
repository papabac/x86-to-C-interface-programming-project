section .text
bits 64
default rel

global dotProductASM

dotProductASM:

    xorps xmm0, xmm0
    xor rax, rax

dot_loop:

    cmp eax, ecx
    jge done

    movss xmm1, [rdx + rax*4]
    mulss xmm1, [r8 + rax*4]
    addss xmm0, xmm1

    inc rax
    jmp dot_loop

done:

    ret