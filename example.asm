    LDA_I #65535
    STA $61440
    LDX_I #0
:LOOP 
    CMX_I #5
    JZ $DONE
    LDA_I #1
    STA $61442
    LDA_I #0
    STA $61442
    INX
    JMP $LOOP
:DONE
    HLT
