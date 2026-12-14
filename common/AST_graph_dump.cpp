#include "AST.h"

#include <assert.h>
#include <stdlib.h>

#include "../common/op_table.h"
#include "../utils/PrintColor.h"

// --------------------------------
//        HELPER FUNCTIONS
// --------------------------------

static int             GenerateNodeDump        (FILE* dot_file, const Node* node, NameTable* name_table, 
                                                int node_idx, int dump_counter);
        
static int             GenerateTreeDump        (FILE* dot_file, const Node* root, NameTable* name_table, 
                                                int* node_idx, int dump_counter);
        
static int             GenerateDotFile         (Tree* tree, const char* dot_filename, int dump_counter);
        
static int             TreeGenerateHtmlFile    (Tree* tree,  const char* html_filename, 
                                                const char* file, int line, const char* func);


int FormatNodeVal(const Node* node, NameTable* name_table, char* val_buff)
{
    assert(node);
    assert(val_buff);

    switch (node->node_type)
    {
        case NUM:
        {
            sprintf(val_buff, "%lg", node->val.num_val);
            break;
        }

        case VAR:
        {
            sprintf(val_buff, "%s", name_table->data[node->val.ram_idx]);
            break;
        }

        case OP:
        {
            OpType op_type = node->val.op_type;
            if (op_type < 0 || op_type >= TOTAL_OPS) sprintf(val_buff, "%s", "UNKNOWN");

            else sprintf(val_buff, "%s", OP_TABLE[op_type].op_name);

            break;
        }

        case STATEMENT_IF:
        {
            sprintf(val_buff, "%s", "IF");
            break;
        }

        case STATEMENT_LINK:
        {
            sprintf(val_buff, "%s", "STMT_LINK");
            break;
        }

        default: sprintf(val_buff, "%s", "UNKNOWN"); break;
    }

    return 0;
}

// -----------MAIN DUMP FUNCTION---------------

int TreeGraphDump(Tree* tree, const char* html_filename, 
                  const char* file, int line, const char* func)
{
    assert(tree);

    TreeGenerateHtmlFile(tree, html_filename, file, line, func);

    return 0;
}

// ---------------------------------------------

static int GenerateNodeDump(FILE* dot_file, const Node* node, NameTable* name_table, int node_idx, int dump_counter) // rootGenerateDotFile helper func
{
    assert(dot_file);
    assert(node);

    const char* type_name = "UNKNOWN";
    const char* bgcolor = "#FFFFE0";

    if (node->node_type >= 0 && node->node_type < TOTAL_NODE_TYPES)
    {
        type_name = NODE_TYPE_TABLE[node->node_type].type_name;
        bgcolor = NODE_TYPE_TABLE[node->node_type].bgcolor; 
    }

    char val_buff[VAL_MAX_SIZE] = {};
    FormatNodeVal(node, name_table, val_buff);

    fprintf(
            dot_file, 
            "        d%d_node_%d [label=<\n"
            "            <TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\" COLOR=\"#354733\" BGCOLOR=\"%s\" CELLPADDING=\"7\">\n"
            "                <TR><TD COLSPAN=\"2\" ALIGN=\"CENTER\"><FONT POINT-SIZE=\"3\"><BR/></FONT>%s<FONT POINT-SIZE=\"3\"><BR/></FONT></TD></TR>\n"
            "                <TR><TD COLSPAN=\"2\" ALIGN=\"CENTER\"><FONT POINT-SIZE=\"3\"><BR/></FONT>%s<FONT POINT-SIZE=\"3\"><BR/></FONT></TD></TR>\n"
            "                <TR>\n"
            "                    <TD PORT=\"l\" WIDTH=\"70\" ALIGN=\"CENTER\"><FONT POINT-SIZE=\"3\"><BR/></FONT>%p<FONT POINT-SIZE=\"3\"><BR/></FONT></TD>\n"
            "                    <TD PORT=\"r\" WIDTH=\"70\" ALIGN=\"CENTER\"><FONT POINT-SIZE=\"3\"><BR/></FONT>%p<FONT POINT-SIZE=\"3\"><BR/></FONT></TD>\n"
            "                </TR>\n"
            "            </TABLE>\n"
            "        >];\n\n",
            dump_counter, node_idx, bgcolor, type_name, val_buff, node->left, node->right
    );
        
    return 0;
}

static int GenerateTreeDump(FILE* dot_file, const Node* root, NameTable* name_table, int* node_idx, int dump_counter)
{
    assert(dot_file);
    assert(root);
    assert(name_table);

    int curr_idx = *(node_idx);
    GenerateNodeDump(dot_file, root, name_table, curr_idx, dump_counter);

    (*node_idx)++; // for children

    if (root->left)
    {
        int left_idx = *node_idx; // left child index (saving it as it's gonna be lost in the next line)
        GenerateTreeDump(dot_file, root->left, name_table, node_idx, dump_counter);
        fprintf(dot_file, "        d%d_node_%d:l -> d%d_node_%d:n\n", dump_counter, curr_idx, dump_counter, left_idx);
        fprintf(dot_file, "        d%d_node_%d -> d%d_node_%d [color=\"#4169E1\", style=\"dashed\", constraint=false];\n", 
                dump_counter, left_idx, dump_counter, curr_idx);
    }

    // else 
    // {
    //     fprintf(dot_file, "        d%d_l_nill_%d [shape=point, color=\"#322e2e\", width=0.1, height=0.1];\n", dump_counter, curr_idx);
    //     fprintf(dot_file, "        d%d_node_%d:s -> d%d_l_nill_%d [color=\"#322e2e\", style=dashed];\n", dump_counter, curr_idx, dump_counter, curr_idx);
    // }

    if (root->right) 
    {
        int right_idx = *node_idx; // right child index (saving it as it's gonna be lost in the next line)
        GenerateTreeDump(dot_file, root->right, name_table, node_idx, dump_counter);
        fprintf(dot_file, "        d%d_node_%d:r -> d%d_node_%d:n\n", dump_counter, curr_idx, dump_counter, right_idx);
        fprintf(dot_file, "        d%d_node_%d -> d%d_node_%d [color=\"#4169E1\", style=\"dashed\", constraint=false];\n", 
                dump_counter, right_idx, dump_counter, curr_idx);
    }

    // else 
    // {
    //     fprintf(dot_file, "        d%d_r_nill_%d [shape=point, color=\"#322e2e\", width=0.1, height=0.1];\n", dump_counter, curr_idx);
    //     fprintf(dot_file, "        d%d_node_%d:s -> d%d_r_nill_%d [color=\"#322e2e\", style=dashed];\n", dump_counter, curr_idx, dump_counter, curr_idx);
    // }

    return 0;
}

static int GenerateDotFile(Tree* tree, const char* dot_filename, int dump_counter)
{
    assert(tree);
    assert(dot_filename);

    FILE* dot_file = fopen(dot_filename, "w");

    if (dot_file == NULL)
    {
        PRINT_RED("%s failed to open %s - cannot generate .dot file for graph dump\n", __func__, dot_filename);
        return 1;
    }

    fprintf(dot_file, "digraph d%d_G {\n", dump_counter);
    fprintf(dot_file, "    rankdir=TB;\n");
    fprintf(dot_file, "    nodesep=0.6;\n\n");
    fprintf(dot_file, "    ranksep=0.7;\n");
    fprintf(dot_file, "    graph [splines=line];\n");
    fprintf(dot_file, "    ratio=\"auto\";\n");
    fprintf(dot_file, "    graph [dpi=150];\n");
    fprintf(dot_file, "    node [shape=plain, fontcolor=\"#212529\", fontname=\"Arial\", fontsize=11];\n");
    fprintf(dot_file, "    edge [color=\"#354733\", arrowsize=0.6]\n\n");

    int start_idx = 0;
    int* node_idx = &start_idx;
    GenerateTreeDump(dot_file, tree->root, tree->name_table, node_idx, dump_counter);

    fprintf(dot_file, "}\n");

    fclose(dot_file);

    return 0;
}

static int TreeGenerateHtmlFile(Tree* tree, const char* html_filename, 
                         const char* file, int line, const char* func)
{
    assert(tree);
    assert(html_filename);


    static int dump_counter = 1;
    static bool is_first_dump = true;


    const char* dot_filename = "temp_dot_file.dot"; // this file's gonna be destroyed
    const char* svg_filename = "temp_svg_file.svg"; // this file's gonna be destroyed

    GenerateDotFile(tree, dot_filename, dump_counter);


    // creating svg
    char temp_term_command[TERM_CMD_MAX_SIZE] = {};


    sprintf(temp_term_command, "dot -Tsvg %s -o %s", dot_filename, svg_filename);


    const char* terminal_command = temp_term_command;


    system(terminal_command);


    FILE* html_file = NULL;


    if (is_first_dump)   html_file = fopen(html_filename, "w");


    else html_file = fopen(html_filename, "a");


    FILE* svg_file = fopen(svg_filename, "r");


    assert(html_file);
    assert(svg_file);
    
    if (is_first_dump)
    {
        fprintf(html_file,
            "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n"
            "    <meta charset=\"UTF-8\">\n"
            "    <title>Tree Dump History</title>\n"
            "    <style>\n"
            "        body { font-family: Arial, sans-serif; background: #f1f5f9; padding: 30px; color: #1e293b; }\n"
            "        \n"
            "        h2 { text-align: center; color: #0f172a; margin-bottom: 30px; font-size: 28px; }\n"
            "        \n"
            "        .dump-section {\n"
            "            max-width: 1200px;\n"
            "            margin: 0 auto 40px auto;\n"
            "            background: white;\n"
            "            padding: 24px;\n"
            "            border-radius: 8px;\n"
            "            border: 1px solid #e2e8f0;\n"
            "            box-shadow: 0 4px 6px -1px rgba(0,0,0,0.05), 0 2px 4px -1px rgba(0,0,0,0.03);\n"
            "            text-align: center;\n"
            "        }\n"
            "        \n"
            "        .dump-section h3 { margin-top: 0; margin-bottom: 15px; font-size: 18px; color: #1e40af; }\n"
            "        \n"
            "        .dash-line {\n"
            "            border: none;\n"
            "            border-top: 2px dashed #cbd5e1;\n"
            "            margin: 20px 0;\n"
            "            width: 100%%;\n"
            "        }\n"
            "        \n"
            "        .light-log {\n"
            "            display: inline-block;\n"
            "            font-family: 'Courier New', monospace;\n"
            "            font-size: 24px;\n"
            "            line-height: 1.6;\n"
            "            color: #334155;\n"
            "            text-align: left;\n"
            "            margin: 0 auto;\n"
            "            padding: 0;\n"
            "        }\n"
            "        \n"
            "        .graph-container { overflow-x: auto; padding: 15px; border: 1px solid #f1f5f9; background: #fafafa; border-radius: 6px; }\n"
            "        svg { max-width: 100%%; height: auto; display: block; margin: 0 auto; }\n"
            "    </style>\n</head>\n<body>\n"
            "    <h2>TREE DUMP HISTORY</h2>\n"
        );

        is_first_dump = false;
    }

    fprintf(html_file, "    <div class=\"dump-section\">\n");

    fprintf(html_file, 
        "        <pre class=\"light-log\">\n"
        "TreeDump #%d was called in %s:%d in function %s()\n"
        "Root address: %p\n"
        "        </pre>\n\n",
        dump_counter, file, line, func, tree->root
    );

    fprintf(html_file, 
        "        <hr class=\"dash-line\">\n"
        "        <div class=\"graph-container\">\n"
    );

    int ch = 0;
    while ((ch = fgetc(svg_file)) != EOF)  fputc(ch, html_file);


    fprintf(html_file, "        </div>\n");
    fprintf(html_file, "    </div>\n\n");   


    fclose(svg_file);
    fclose(html_file);


    remove(dot_filename);
    remove(svg_filename);

    dump_counter++;
    return 0;
}
