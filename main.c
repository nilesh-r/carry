#include <stdio.h>
#include <stdlib.h> 
#include <ctype.h>
#include <string.h>

#define MAX_TOKEN_LEN 100
typedef enum {
    TOKEN_INT, TOKEN_IF,
    TOKEN_IDENTIFIER, TOKEN_NUMBER,
    TOKEN_ASSIGN, TOKEN_PLUS, TOKEN_MINUS,
    TOKEN_LPAREN, TOKEN_RPAREN, 
    TOKEN_LBRACE, TOKEN_RBRACE, 
    TOKEN_SEMICOLON,
    TOKEN_EQUAL, 
    TOKEN_UNKNOWN, TOKEN_EOF
} TokenType;

typedef struct 

{
    TokenType type;
    char text[MAX_TOKEN_LEN];
} Token;
void getNextToken(FILE *file, Token *token) 
{
    int c;
    int len = 0;
    while ((c = fgetc(file)) != EOF) 
    {
        if (isspace(c)) continue; 
        if (isalpha(c)) 
        {
            token->text[len++] = c;
            while (isalnum(c = fgetc(file))) 
            {
                if (len < MAX_TOKEN_LEN - 1) token->text[len++] = c;
            }
            ungetc(c, file);
            token->text[len] = '\0';
            if (strcmp(token->text, "int") == 0) token->type = TOKEN_INT;
            else if (strcmp(token->text, "if") == 0) token->type = TOKEN_IF;
            else token->type = TOKEN_IDENTIFIER;
            return;
        }
        if (isdigit(c)) {
            token->text[len++] = c;
            while (isdigit(c = fgetc(file))) 
            {
                if (len < MAX_TOKEN_LEN - 1) token->text[len++] = c;
            }
            ungetc(c, file);
            token->text[len] = '\0';
            token->type = TOKEN_NUMBER;
            return;
        }
        switch (c) 
        {
            case '=':
                if ((c = fgetc(file)) == '=') 
                {
                    token->type = TOKEN_EQUAL;
                    strcpy(token->text, "==");
                } else 
                {
                    ungetc(c, file);
                    token->type = TOKEN_ASSIGN;
                    strcpy(token->text, "=");
                }
                return;
            case '+': token->type = TOKEN_PLUS; token->text[0] = c; token->text[1] = '\0'; return;
            case '-': token->type = TOKEN_MINUS; token->text[0] = c; token->text[1] = '\0'; return;
            case '(': token->type = TOKEN_LPAREN; token->text[0] = c; token->text[1] = '\0'; return;
            case ')': token->type = TOKEN_RPAREN; token->text[0] = c; token->text[1] = '\0'; return;
            case '{': token->type = TOKEN_LBRACE; token->text[0] = c; token->text[1] = '\0'; return;
            case '}': token->type = TOKEN_RBRACE; token->text[0] = c; token->text[1] = '\0'; return;
            case ';': token->type = TOKEN_SEMICOLON; token->text[0] = c; token->text[1] = '\0'; return;
        }
        token->type = TOKEN_UNKNOWN;
        token->text[0] = c;
        token->text[1] = '\0';
        return;
    }

    token->type = TOKEN_EOF;
    token->text[0] = '\0';
}
int main(int argc, char *argv[]) 
{
    if (argc < 2) 
    {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1); 
    }
    char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }
    printf("Tokenizing file: %s\n", filename);
    Token token;
    do {
        getNextToken(file, &token);
        printf("Token Type: %d, Text: '%s'\n", token.type, token.text);
    } while (token.type != TOKEN_EOF);
    fclose(file);
    return 0;
}