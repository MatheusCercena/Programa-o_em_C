//
// Created by user01 on 10/07/2026.
//

#ifndef PROGRAMACAO_EM_C_BYTECODEREADER_H
#define PROGRAMACAO_EM_C_BYTECODEREADER_H

typedef enum OpCode {
    HALT,
    PUSH,
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    JMP,
    JEQ,
    JLT,
    DUP,
    SWAP,
    LOAD,
    STORE,
    LLOAD,
    LSTORE,
    CALL,
    RET,
    PRINT
} OpCode;

void initialize(int* bytecode_);


#endif //PROGRAMACAO_EM_C_BYTECODEREADER_H
