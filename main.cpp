#include <stdlib.h>

#include "backend/code_generator.h"
#include "frontend/parser.h"
#include "utils/PrintColor.h"


const char* ASM_FILENAME = "asm_code.asm";
const char* EXPR_FILENAME = "data/math_expr.txt";

int main(void)
{
    Tree AST = {};
    ParseTree(&AST, EXPR_FILENAME);
    if (AST.root == NULL) PRINT_RED("AST is NULL");

    GenerateAsm(&AST, ASM_FILENAME);

    return EXIT_SUCCESS;
}