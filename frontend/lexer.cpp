#include "lexer.h"

#include <assert.h>
#include <stdio.h>

#include "../common/key_word_table.h"
#include "../common/name_table.h"
#include "../common/op_table.h"
#include "../utils/FileTools.h"
#include "../utils/FloatTools.h"
#include "../utils/StringTools.h"

static int          TokenCtor              (Token* token, const char* val_buff, NameTable* name_table);

static int          TokenListCtor          (TokenList* token_list, int capacity);

static const char*  GetTokenType           (Token token);

static int          TokenizeNum            (const char** file_buff, char* val_buff);

static int          TokenizeWord           (const char** file_buff, char* val_buff);

static int          TokenizeOp             (const char** file_buff, char* val_buff);

static int          Tokenize               (const char* file_buff, TokenList* token_list);


int TokenizeFile(const char* filename, TokenList* token_list)
{
    assert(filename);
    assert(token_list);

    int size = GetFileSize(filename);

    char* file_buff = (char*)calloc(size + 1, sizeof(char));

    if (file_buff == NULL)
    {
        PRINT_RED("callocation failure in %s\n", __func__);
        return 1;
    }

    ReadFromFile(filename, file_buff, size);
    StripSpaces(file_buff);

    TokenListCtor(token_list, size + 1);

    Tokenize(file_buff, token_list);

    free(file_buff);

    return 0;
}

int TokenListDtor(TokenList* list)
{
    assert(list);

    free(list->data);
    list->data     = NULL;
    list->size     = 0;
    list->capacity = 0;
    list->pos      = 0;

    return 0;
}

bool IsCurrTokenOp(TokenList* token_list, OpType target_op)
{
    assert(token_list);

    Token curr = token_list->data[token_list->pos];
    return (curr.token_type == TOKEN_OP && curr.token_value.op_type == target_op);
}

int PrintTokenList(TokenList* token_list)
{
    assert(token_list);

    int size = token_list->size;

    for (int i = 0; i < size; i++)
    {
        Token curr_token = token_list->data[i];

        printf("Token #%d: type=%s\n", i, GetTokenType(curr_token));
    }

    return 0;
}

static int TokenCtor(Token* token, const char* val_buff, NameTable* name_table)
{
    assert(val_buff);
    assert(token);


    if (IsStrDouble(val_buff))
    {   
        token->token_type = TOKEN_NUM;
        token->token_value.num_val = strtod(val_buff, NULL);
        return 0;
    }

    for (size_t i = 0; i < TOTAL_KEY_WORDS; i++)
    {
        if (strcmp(val_buff, KEY_WORD_TABLE[i].name) == 0)
        {
            token->token_type = KEY_WORD_TABLE[i].type;
            return 0;
        }
    }

    for (int i = 0; i < TOTAL_OPS; i++)
    {
        if (strcmp(val_buff, OP_TABLE[i].designation) == 0)
        {
            token->token_type = TOKEN_OP;
            token->token_value.op_type = OP_TABLE[i].op;
            return 0;
        }
    }

    // otherwise it is a variable

    //FIXME: variable can have any name like "@"
    token->token_type = TOKEN_VAR;
    token->token_value.ram_idx = NameSetOrGet(name_table, strdup(val_buff));

    return 0;
    
}

static int TokenListCtor(TokenList* token_list, int capacity)
{
    assert(token_list);

    Token* tokens_data = (Token*)calloc(capacity, sizeof(Token));

    if (tokens_data == NULL)
    {
        PRINT_RED("callocation failure in %s\n", __func__);
        return 1;
    }

    token_list->data = tokens_data;
    token_list->size = 0;
    token_list->capacity = capacity;
    token_list->pos = 0;

    token_list->name_table = (NameTable*)calloc(1, sizeof(NameTable));
    NameTableCtor(token_list->name_table, 256); //FIXME: magic number

    return 0;
}

static int TokenizeNum(const char** file_buff, char* val_buff)
{
    assert(file_buff);
    assert(val_buff);

    int curr_idx = 0;
    while (isdigit(**file_buff) || **file_buff == '.')
    {
        val_buff[curr_idx] = **file_buff;
        curr_idx++;
        (*file_buff)++;
    }
    
    val_buff[curr_idx] = '\0';

    return 0;
}

static int TokenizeWord(const char** file_buff, char* val_buff)
{
    assert(file_buff);
    assert(val_buff);

    int curr_idx = 0;
    while (isalnum(**file_buff) || **file_buff == '_') // if we got here, then first symbol is already not a digit hence it is a variable
    {
        val_buff[curr_idx] = **file_buff;
        curr_idx++;
        (*file_buff)++;
    }

    val_buff[curr_idx] = '\0';

    return 0;
}

static int TokenizeOp(const char** file_buff, char* val_buff)
{
    assert(file_buff);
    assert(val_buff);

    char curr = **file_buff;
    char peek_next = *(*file_buff + 1); // for case like ==, <=, >=

    val_buff[0] = curr;
    (*file_buff)++; // first symbol taken

    if ((curr == '=' || curr == '>' || curr == '<' || curr == '!') && peek_next == '=')
    {
        val_buff[1] = peek_next;
        val_buff[2] = '\0';
        (*file_buff)++; // second symbol taken
    }

    else val_buff[1] = '\0';

    return 0;
}

static int Tokenize(const char* file_buff, TokenList* token_list)
{
    assert(file_buff);
    assert(token_list);

    token_list->size = 0;
    token_list->pos = 0;

    while (*file_buff != '\0')
    {
        char val_buff[256] = {};

        if (isdigit(*file_buff) || *file_buff == '.') TokenizeNum(&file_buff, val_buff);

        else if (isalpha(*file_buff) || *file_buff == '_') TokenizeWord(&file_buff, val_buff);

        else TokenizeOp(&file_buff, val_buff);

        Token* curr_token = &token_list->data[token_list->size];

        if (TokenCtor(curr_token, val_buff, token_list->name_table) != 0)
        {
            PRINT_RED("Unknown word '%s' in %s\n", val_buff, __func__);
            return 1;
        }

        token_list->size++;
    }


    token_list->data[token_list->size].token_type = TOKEN_END;

    return 0;
}



static const char* GetTokenType(Token token)
{
    #define CASE_ENUM(x) case x: return #x;

    switch (token.token_type)
    {
        CASE_ENUM(TOKEN_NUM)
        CASE_ENUM(TOKEN_VAR)
        CASE_ENUM(TOKEN_OP)
        CASE_ENUM(TOKEN_IF)
        CASE_ENUM(TOKEN_LPAREN)
        CASE_ENUM(TOKEN_RPAREN)
        CASE_ENUM(TOKEN_LBRACE)
        CASE_ENUM(TOKEN_RBRACE)
        CASE_ENUM(TOKEN_SEMICOLON)
        CASE_ENUM(TOKEN_END)
        default: return "UNKNOWN_TOKEN_TYPE";
    }

    #undef CASE_ENUM
}
