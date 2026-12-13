#ifndef CODE_GENERATOR_H

#define CODE_GENERATOR_H

#include "../common/AST.h"

int     GenerateAsm     (const Tree* ast, const char* asm_filename);

#endif