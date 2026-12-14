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
    TREE_GRAPH_DUMP(&AST, "dump/tree_dump.html");
    if (AST.root == NULL) PRINT_RED("AST is NULL");

    GenerateAsm(&AST, ASM_FILENAME);

    

    return EXIT_SUCCESS;
}

//TODO: 1. Tree Dump
//      2. Tree now has name_table
//      3. Destroy name_table somewhere
//      4. code_generator also has to work with name_table

// TODO: reorganize SPU
//       1. MakeFile
//       2. 