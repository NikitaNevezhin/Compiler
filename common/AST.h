#ifndef AST_H

#define AST_H

#include <stdio.h>


// ---------------------------------------------
//              General defines
// ---------------------------------------------

#define POIZON -1776.911

#define TERM_CMD_MAX_SIZE 256  // idk, let it be 256
#define VAL_MAX_SIZE 256       // still no idea what to choose

#define TOTAL_NODE_TYPES 6
#define TOTAL_OPS OP_NONE
#define TOTAL_VARS 3

#define TREE_GRAPH_DUMP(tree, html_filename) TreeGraphDump(tree, html_filename, __FILE__, __LINE__, __func__);

// ----------------------------------
//        GENERAL STRUCTURES
// ----------------------------------

enum NodeType
{
    NUM,
    VAR,
    OP,

    STATEMENT_LINK,
    STATEMENT_IF,
    STATEMENT_PRINT
};

enum OpType
{   
    // math operations
    ADD,
    SUB,
    MUL,
    DIV,
    POW,
    SIN,
    COS,
    TAN,
    COT,
    LN,
    ARCSIN,
    ARCCOS,
    ARCTAN,
    SINH,
    COSH,
    TANH,
    EXP,
    SQRT,

    // programming operations
    ASSIGN,

    OP_NONE
};

enum VarIdx
{
    VAR_X,
    VAR_Y,
    VAR_Z,
    VAR_NONE = -1
};

union NodeVal
{
    double num_val;
    OpType op_type;
    VarIdx var_idx;
};

struct Node
{
    NodeType node_type;
    NodeVal val;

    Node* left;
    Node* right;

    Node* parent;
};

struct Tree
{
    Node* root;
    int total_nodes;
};

struct VarInfo
{
    VarIdx idx;
    const char* name;
};

const VarInfo VAR_TABLE[TOTAL_VARS] =
{
    {VAR_X, "x"},
    {VAR_Y, "y"},
    {VAR_Z, "z"}
};

// -------------------------------------
//      HELPER STRUCTURES FOR DUMP
// -------------------------------------

struct NodeTypeInfo
{
    NodeType node_type;
    const char* type_name;
    const char* bgcolor;
};

const NodeTypeInfo NODE_TYPE_TABLE[TOTAL_NODE_TYPES] =
{             
    {            NUM,        "NUM", "#E3F2FD" },                          // USER!!!!!!!!!!!
    {            VAR,        "VAR", "#C1E1C1" },                          // DONT CHANGE THE ORDER!!!!!
    {             OP,         "OP", "#FFF3E0" },                          // GET THE FUCK OUT!!!!!!!!!
    { STATEMENT_LINK,  "LINK_STMT", "#C4CED4" },
    {   STATEMENT_IF,    "IF_STMT", "#CBC3E3" },
    {STATEMENT_PRINT, "PRINT_STMT", "#FF00FF" }
};


// -----------------
//   GENERAL TOOLS
// -----------------

Node*        NewNode             (NodeType node_type, NodeVal val, Node* left, Node* right);
 
int          NodeDestroy         (Node* node);

int          TreeInit            (Tree* tree);

int          TreeDestroy         (Tree* tree);

bool         IsLeaf              (Node* node);

Node*        CopySubtree         (const Node* root);

void         PrintTree           (Node* root);
    
void         FprintTree          (FILE* tree_file, Node* root);

// ------------------
// GRAPH DUMP SECTION
// ------------------

int             FormatNodeVal           (const Node* node, char* val_buff);
        
int             TreeGraphDump           (Tree* tree, const char* html_filename, 
                                         const char* file, int line, const char* func);
                                 
#endif