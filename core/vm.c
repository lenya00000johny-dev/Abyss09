#include "vm.h"

/* One invocation runs a single tick. Only data RAM survives STOP. */
int execute(Machine *m, const uint8_t *code, size_t size) {
    uint32_t stack[VM_STACK], a, b;
    unsigned sp=0;
    size_t pc=0;
    for (unsigned fuel=0; fuel<VM_LIMIT; ++fuel) {
        if (pc>=size || size-pc<3 || pc%3) return BAD_PC;
        unsigned op=code[pc], arg=code[pc+1] | (unsigned)code[pc+2]<<8;
        pc+=3;
        switch (op) {
        case STOP: return sp ? BAD_STACK : OK;
        case PUSH: case LOAD:
            if (sp==VM_STACK) return BAD_STACK;
            if (op==LOAD && arg>=VM_CELLS) return BAD_ADDRESS;
            stack[sp++]=op==PUSH ? arg : m->cell[arg];
            break;
        case STORE:
            if (!sp) return BAD_STACK;
            if (arg>=VM_CELLS) return BAD_ADDRESS;
            m->cell[arg]=stack[--sp]; break;
        case JUMP: pc=arg; break;
        case JZ:
            if (!sp) return BAD_STACK;
            if (!stack[--sp]) pc=arg;
            break;
        case FETCH: case PUT:
            if (sp < (op==PUT ? 2u : 1u)) return BAD_STACK;
            a=stack[--sp];
            if (arg>=VM_CELLS || a>=VM_CELLS-arg) return BAD_ADDRESS;
            if (op==FETCH) stack[sp++]=m->cell[arg+a];
            else m->cell[arg+a]=stack[--sp];
            break;
        default:
            if (op>QUOT) return BAD_OPCODE;
            if (sp<2) return BAD_STACK;
            b=stack[--sp]; a=stack[--sp];
            if ((op==MOD || op==QUOT) && !b) return ZERO_DIV;
            switch (op) {
            case ADD: a+=b; break;
            case SUB: a-=b; break;
            case MUL: a*=b; break;
            case MOD: a%=b; break;
            case QUOT: a/=b; break;
            case BAND: a&=b; break;
            case EQ: a=a==b; break;
            case LT: a=a<b; break;
            case GT: a=a>b; break;
            default: return BAD_OPCODE;
            }
            stack[sp++]=a;
        }
    }
    return TIMEOUT;
}
