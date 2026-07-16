//
// Created by user01 on 10/07/2026.
//

#include <stdio.h>

#include "BytecodeReader.h"

int main(void) {
    // int bytecode_[] = {
    //     PUSH, 5, LSTORE, 0,
    //     PUSH, 3, LSTORE, 1,
    //     PUSH, 0, LSTORE, 2,
    //     PUSH, 1, LSTORE, 3,
    //     LLOAD, 0,
    //     LLOAD, 1,
    //     CALL, 23,
    //     HALT,
    //     //BLOCO IF
    //     LLOAD, 3,
    //     PRINT,
    //     RET,
    //     //BLOCO ELSE
    //     LLOAD, 2,
    //     PRINT,
    //     RET
    // };
    int bytecode_[] = {
        PUSH, 5, LSTORE, 0,
        PUSH, 3, LSTORE, 1,
        PUSH, 0, LSTORE, 2,
        PUSH, 1, LSTORE, 3,
        LLOAD, 0,
        LLOAD, 1,
        JLT, 27,
        //BLOCO ELSE
        LLOAD, 3,
        PRINT,
        JMP, 30,
        //BLOCO IF
        LLOAD, 2,
        PRINT,
        HALT
    };

    // int a = 5;
    // int b = 3;
    // int error = 0;
    // int success = 1;
    //
    // if (a < b) {
    //     printf("%d", success);
    // } else {
    //     printf("%d", error);
    // }
    //
    initialize(bytecode_);

    return 0;
}
