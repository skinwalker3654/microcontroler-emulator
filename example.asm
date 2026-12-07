    lda_i #65535
    sta $61440 
    ldx_i #0
:loop
    cmx_i #5
    jz $done
    lda_i #1
    sta $61442 
    lda_i #0
    sta $61442
    inx
    jmp $loop
:done
    hlt
