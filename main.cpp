#include <stdlib.h>

#include "frontend/parser.h"
#include "utils/PrintColor.h"


const char* TEX_FILENAME = "dump/tex_dump.tex";
const char* EXPR_FILENAME = "data/math_expr.txt";

int main(void)
{
    Tree AST = {};
    ParseTree(&AST, EXPR_FILENAME);
    if (AST.root == NULL) PRINT_RED("AST is NULL");

    TREE_GRAPH_DUMP(&AST, "dump/tree_dump.html");

    return EXIT_SUCCESS;
}