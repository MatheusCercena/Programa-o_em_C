//
// Created by user01 on 10/07/2026.
//

#include "BytecodeReader.h"

int main(void) {
    int bytecode_[] = {
        PUSH,
        5,
        PUSH,
        10,
        ADD,
        PRINT,
        PUSH,
        9,
        SUB,
        PRINT,
        HALT
    };

    initialize(bytecode_);

    return 0;
}
