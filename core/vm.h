#ifndef TIDE_VM_H
#define TIDE_VM_H
#include <stdint.h>
#include <stddef.h>
enum { STOP, PUSH, LOAD, STORE, ADD, SUB, MUL, MOD, BAND, EQ, LT, GT,
       JUMP, JZ, FETCH, PUT, QUOT };
enum { VM_CELLS=512, VM_STACK=32, VM_LIMIT=8192 };
typedef struct { uint32_t cell[VM_CELLS]; } Machine;
enum { OK, BAD_PC, BAD_STACK, BAD_ADDRESS, BAD_OPCODE, TIMEOUT, ZERO_DIV };
int execute(Machine *m, const uint8_t *code, size_t size);
#endif
