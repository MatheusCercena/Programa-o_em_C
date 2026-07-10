cmake_minimum_required(VERSION 4.3)
project(Programacao_em_C C)

set(CMAKE_C_STANDARD 11)

add_executable(main
        main.c
        src/DynamicString.c
        src/DynamicString.h
        src/DB.c
        src/DB.h
)

add_executable(DynamicStringTest
        src/DynamicStringTest.c
        src/DynamicString.c
        src/DynamicString.h
)

add_executable(DBTest
        src/DBTest.c
        src/DB.c
        src/DB.h
)

add_executable(BytecodeReader
        src/BytecodeReader.c
        src/BytecodeReader.h
        src/BytecodeReaderTest.c
)