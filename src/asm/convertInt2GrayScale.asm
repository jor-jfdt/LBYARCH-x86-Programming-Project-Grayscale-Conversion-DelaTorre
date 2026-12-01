section .data
    one dq 1.0
    ratio dq 255.0

section .text
    global imgCvtGrayIntToDouble
    extern malloc

imgCvtGrayIntToDouble:
    PUSH r12   
    PUSH r13
    PUSH r14                

    SUB rsp, 32             ;reserve 32 byte for shadow space for malloc

    IMUL rcx, rdx           ; m * n
    MOV r12, rcx            ;r12 now contains the number of elements in the array
    MOV r14, r8             ;r14 now contains the pixel array

    LEA rcx, [r12 * 8]      ; m * n * 8 bytes
    call malloc             ; allocate 64-bit array with m * n size on rax
    CMP rax, 0              ; check if allocation fails
    JZ end                  ; end if fail

    CMP r12, 0              ; if 0 pixels then end
    JZ end
    
    MOVSD xmm1, [rel one]   ;store 1
    DIVSD xmm1, [rel ratio] ;pre-compute 1/255

    XOR rcx, rcx            ;reset counter for loop

loop:
    MOVZX edx, byte [r14 + rcx]  ;access the 8bit unsigned int
    CVTSI2SD xmm2, edx           ;convert to double precision
    MULSD xmm2, xmm1             ;value * pre computed ratio
    MOVSD [rax + rcx * 8], xmm2  ;store on rax

    INC rcx                      ;inc index
    CMP rcx, r12                 ;check if end loop
    JB loop
    
end:
    ADD rsp, 32
    POP r14
    POP r13
    POP r12
    ret
    