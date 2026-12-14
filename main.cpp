#include <stdlib.h>

#include "backend/code_generator.h"
#include "frontend/parser.h"
#include "utils/PrintColor.h"


const char* ASM_FILENAME  = "asm_code.asm";
const char* CODE_FILENAME = "data/my_code.txt";

int main(void)
{
    Tree AST = {};
    ParseTree(&AST, CODE_FILENAME);
    TREE_GRAPH_DUMP(&AST, "dump/tree_dump.html");
    if (AST.root == NULL) PRINT_RED("AST is NULL");

    GenerateAsm(&AST, ASM_FILENAME);

    return EXIT_SUCCESS;
}
