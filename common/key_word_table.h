#ifndef KEY_WORD_TABLE_H

#define KEY_WORD_TABLE_H

#include "../frontend/lexer.h"

#define TOTAL_KEY_WORDS sizeof(KEY_WORD_TABLE) / sizeof(KEY_WORD_TABLE[0])

struct KeyWord
{
    const char* name;
    TokenType type;
};

const KeyWord KEY_WORD_TABLE[] =
{
    {     "(",        TOKEN_LPAREN },
    {     ")",        TOKEN_RPAREN },
    {     "{",        TOKEN_LBRACE },
    {     "}",        TOKEN_RBRACE },
    {     ";",     TOKEN_SEMICOLON }, 
    {    "if",            TOKEN_IF },
    { "print",         TOKEN_PRINT }
};

#endif