#include "code_generator.h"

#include <assert.h>

#include "../common/op_table.h"
#include "../utils/PrintColor.h"

static int   GenerateSubtree     (const Node* root, FILE* asm_file, int* label_counter);


int GenerateAsm(const Tree* ast, const char* asm_filename)
{
    assert(ast);
    assert(asm_filename);

    FILE* asm_file = fopen(asm_filename, "w");

    if (asm_file == NULL)
    {
        PRINT_RED("Failed to open asm_file in %s\n", __func__);
        return 1;
    }

    int label_counter = 0;
    GenerateSubtree(ast->root, asm_file, &label_counter);
    fprintf(asm_file, "HLT\n");

    fclose(asm_file);

    return 0;
}

static int GenerateSubtree(const Node* root, FILE* asm_file, int* label_counter)
{
    assert(asm_file);
    assert(label_counter);

    if (root == NULL) return 0;

    switch (root->node_type)
    {
        case STATEMENT_LINK:
        {
            GenerateSubtree(root->left, asm_file, label_counter);
            GenerateSubtree(root->right, asm_file, label_counter);
            break;
        }

        case NUM:
        {
            fprintf(asm_file, "PUSH %lg\n", root->val.num_val);
            break;
        }

        case VAR:
        {   
            fprintf(asm_file, "PUSH %d\n", root->val.ram_idx);
            fprintf(asm_file, "POPr AX\n");
            fprintf(asm_file, "PUSHM [AX]\n");
            break;
        }

        case OP:
        {
            if (root->val.op_type == ASSIGN)
            {
                GenerateSubtree(root->right, asm_file, label_counter);
                
                fprintf(asm_file, "PUSH %d\n", root->left->val.ram_idx);
                fprintf(asm_file, "POPr AX\n");
                fprintf(asm_file, "POPM [AX]\n");
                break;
            }

            GenerateSubtree(root->left, asm_file, label_counter);
            GenerateSubtree(root->right, asm_file, label_counter);

            fprintf(asm_file, "%s\n", OP_TABLE[root->val.op_type].op_name);
            break;
        }

        case STATEMENT_IF:
        {
            int curr_label = *label_counter;
            (*label_counter)++;

            if (root->left->node_type != OP)
            {
                GenerateSubtree(root->left, asm_file, label_counter);
                fprintf(asm_file, "PUSH 0\n");
                fprintf(asm_file, "JE :%d\n", curr_label);
                GenerateSubtree(root->right, asm_file, label_counter);
                fprintf(asm_file, ":%d\n", curr_label);
                break;
            }

            Node* condition = root->left;

            GenerateSubtree(condition->left, asm_file, label_counter);
            GenerateSubtree(condition->right, asm_file, label_counter);
            
            fprintf(asm_file, "%s :%d\n", OP_TABLE[condition->val.op_type].op_name, curr_label);
            GenerateSubtree(root->right, asm_file, label_counter);
            fprintf(asm_file, ":%d\n", curr_label);
            break;
        }

        case STATEMENT_PRINT:
        {
            GenerateSubtree(root->left, asm_file, label_counter);
            fprintf(asm_file, "OUT\n\n");
            break;  
        }

        default: 
            PRINT_RED("Unknown node in %s, could not generate asm file\n", __func__);
            break;
    }

    return 0;
}

