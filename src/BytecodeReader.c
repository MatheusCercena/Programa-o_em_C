//
// Created by user01 on 10/07/2026.
//

#include "BytecodeReader.h"

#include <stdio.h>
#include <stdlib.h>

#define STACK_SIZE 256

static int running = 0;
static int ip = 0;
static int top = 0;
static int* stack = NULL;
static int* bytecode = NULL;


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

void jump(const int nextIp) {
    ip = nextIp;
}

void jumpIfEqual() {
    const int val = peek();
    printf("%d\n", val);
}

void jumpIfLessThan() {
    const int val = peek();
    printf("%d\n", val);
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
            jump(fetch());
            break;
        case JEQ:
            break;
        case JLT:
            break;
        case LOAD:
            break;
        case STORE:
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
    if (stack == NULL) {
        fprintf(stderr, "Error: out of memory.\n");
        exit(EXIT_FAILURE);
    }

    running = 1;
    bytecode = bytecode_;

    while (running == 1) {
        OpCode op_code = fetch();
        execute(op_code);
    }

    running = 0;
    free(stack);
}

