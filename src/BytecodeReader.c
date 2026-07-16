//
// Created by user01 on 10/07/2026.
//

#include "BytecodeReader.h"

#include <stdio.h>
#include <stdlib.h>


#define REGS_SIZE 8
#define STACK_SIZE 256
#define CALL_STACK_SIZE 64
#define MEM_SIZE 1024

static int running = 0;
static int ip = 0;
static int top = 0;
static int call_stack_top = 0;

static int* bytecode = NULL;
static int* stack = NULL;
static int* call_stack = NULL;
static int* vm_memory = NULL;
static int* locals = NULL;

void push(const int val) {
    if (top >= STACK_SIZE) {
        fprintf(stderr, "Stack Overflow.\n");
        exit(EXIT_FAILURE);
    }
    stack[top] = val;
    top++;
}

int pop() {
    if (top <= 0) {
        fprintf(stderr, "Out of bonds exception.\n");
        exit(EXIT_FAILURE);
    }
    top--;
    return stack[top];
}

int peek() {
    if (top <= 0) {
        fprintf(stderr, "Out of bonds exception.\n");
        exit(EXIT_FAILURE);
    }
    return stack[top-1];
}

void halt() {
    running = 0;
}

OpCode fetch() {
    const OpCode op_code = (OpCode)bytecode[ip];
    ip++;
    return op_code;
}

void multiply() {
    const int a = pop();
    const int b = pop();
    const int result = a*b;
    push(result);
}

void divide() {
    const int a = pop();
    const int b = pop();
    const int result = b/a;
    push(result);
}

void module () {
    const int a = pop();
    const int b = pop();
    const int result = b%a;
    push(result);
}

void swap() {
    const int a = pop();
    const int b = pop();
    push(a);
    push(b);
}

void duplicate() {
    const int a = peek();
    push(a);
}

void add() {
    const int a = pop();
    const int b = pop();
    const int result = a+b;
    push(result);
}

void sub() {
    const int a = pop();
    const int b = pop();
    const int result = b-a;
    push(result);
}

void print() {
    const int val = peek();
    printf("%d\n", val);
}

void jump() {
    const int target = fetch();
    ip = target;
}

void jumpIfEqual() {
    const int target = fetch();
    const int b = pop();
    const int a = pop();
    if (a == b) ip = target;
}

void jumpIfLessThan() {
    const int target = fetch();
    const int b = pop();
    const int a = pop();
    if (a < b) ip = target;
}

void store() {
    const int address = pop();
    const int value = pop();
    vm_memory[address] = value;
}

void load() {
    const int address = pop();
    const int value = vm_memory[address];
    push(value);
}

void storeLocal() {
    const int pos = fetch();
    const int value = pop();
    locals[pos] = value;
}

void loadLocal() {
    const int pos = fetch();
    const int val = locals[pos];
    push(val);
}


void call() {
    const int function_address = fetch();
    call_stack[call_stack_top] = ip;
    ip = function_address;
}

void ret() {
    ip = call_stack[call_stack_top];
    call_stack_top--;
}

int execute(const OpCode op_code) {
    switch (op_code) {
        case PUSH:
            push(fetch());
            break;
        case ADD:
            add();
            break;
        case SUB:
            sub();
            break;
        case PRINT:
            print();
            break;
        case MUL:
            multiply();
            break;
        case DIV:
            divide();
            break;
        case MOD:
            module();
            break;
        case SWAP:
            swap();
            break;
        case DUP:
            duplicate();
            break;
        case JMP:
            jump();
            break;
        case JEQ:
            jumpIfEqual();
            break;
        case JLT:
            jumpIfLessThan();
            break;
        case LOAD:
            load();
            break;
        case STORE:
            store();
            break;
        case LLOAD:
            loadLocal();
            break;
        case LSTORE:
            storeLocal();
            break;
        case CALL:
            call();
            break;
        case RET:
            ret();
            break;
        case HALT:
            halt();
        default:
            return 1;
    }
    return 0;
}

void initialize(int* bytecode_) {

    stack = malloc(sizeof(int)*STACK_SIZE);
    if (stack == NULL) goto OUT_OF_MEMOMRY;

    call_stack = malloc(sizeof(int)*CALL_STACK_SIZE);
    if (call_stack == NULL) goto OUT_OF_MEMOMRY;

    vm_memory = malloc(sizeof(int)*MEM_SIZE);
    if (vm_memory == NULL)  goto OUT_OF_MEMOMRY;

    locals = malloc(sizeof(int)*REGS_SIZE);
    if (locals == NULL)  goto OUT_OF_MEMOMRY;

    running = 1;
    bytecode = bytecode_;

    while (running == 1) {
        OpCode op_code = fetch();
        execute(op_code);
    }

    running = 0;
    free(stack);

    return;
    OUT_OF_MEMOMRY:
    fprintf(stderr, "Error: out of memory.\n");
    exit(EXIT_FAILURE);

}

