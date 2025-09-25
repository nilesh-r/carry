#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum 
{
    TOKEN_INT, TOKEN_IF,
    TOKEN_IDENTIFIER, TOKEN_NUMBER,
    TOKEN_ASSIGN, TOKEN_PLUS, TOKEN_MINUS,
    TOKEN_LPAREN, TOKEN_RPAREN,
    TOKEN_LBRACE, TOKEN_RBRACE,
    TOKEN_SEMICOLON, TOKEN_EQUAL,
    TOKEN_EOF
} TokenType;

typedef struct 
{
    TokenType type;
    char text[100];
} Token;

Token current_token;
FILE* source_file;

void get_next_token() 
{
    int c;
    int len = 0;
    while ((c = fgetc(source_file)) != EOF) 
    {
        if (isspace(c)) continue;
        if (c == '/') {
            if ((c = fgetc(source_file)) == '/') 
            {
                while ((c = fgetc(source_file)) != '\n' && c != EOF);
                continue; 
            } else 
            {
                ungetc(c, source_file);
            }
        }
        if (isalpha(c)) 
        {
            current_token.text[len++] = c;
            while (isalnum(c = fgetc(source_file))) 
            {
                if (len < 99) current_token.text[len++] = c;
            }
            ungetc(c, source_file);
            current_token.text[len] = '\0';
            if (strcmp(current_token.text, "int") == 0) current_token.type = TOKEN_INT;
            else if (strcmp(current_token.text, "if") == 0) current_token.type = TOKEN_IF;
            else current_token.type = TOKEN_IDENTIFIER;
            return;
        }
        if (isdigit(c)) 
        {
            current_token.text[len++] = c;
            while (isdigit(c = fgetc(source_file))) 
            {
                if (len < 99) current_token.text[len++] = c;
            }
            ungetc(c, source_file);
            current_token.text[len] = '\0';
            current_token.type = TOKEN_NUMBER;
            return;
        }

        switch (c) 
        {
            case '=':
                if ((c = fgetc(source_file)) == '=') 
                {
                    current_token.type = TOKEN_EQUAL;
                    strcpy(current_token.text, "==");
                } else 
                {
                    ungetc(c, source_file);
                    current_token.type = TOKEN_ASSIGN;
                    strcpy(current_token.text, "=");
                }
                return;
            case '+': current_token.type = TOKEN_PLUS; current_token.text[0] = c; current_token.text[1] = '\0'; return;
            case '-': current_token.type = TOKEN_MINUS; current_token.text[0] = c; current_token.text[1] = '\0'; return;
            case '(': current_token.type = TOKEN_LPAREN; current_token.text[0] = c; current_token.text[1] = '\0'; return;
            case ')': current_token.type = TOKEN_RPAREN; current_token.text[0] = c; current_token.text[1] = '\0'; return;
            case '{': current_token.type = TOKEN_LBRACE; current_token.text[0] = c; current_token.text[1] = '\0'; return;
            case '}': current_token.type = TOKEN_RBRACE; current_token.text[0] = c; current_token.text[1] = '\0'; return;
            case ';': current_token.type = TOKEN_SEMICOLON; current_token.text[0] = c; current_token.text[1] = '\0'; return;
        }
    }
    current_token.type = TOKEN_EOF;
    current_token.text[0] = '\0';
}

typedef enum 
{
    NODE_VAR_DECL, NODE_ASSIGN, NODE_IF,
    NODE_BINOP, NODE_IDENTIFIER, NODE_NUMBER,
    NODE_STATEMENTS
} NodeType;

typedef struct ASTNode 
{
    NodeType type;
    struct ASTNode *left, *right, *cond, *body;
    char value[100];
} ASTNode;

ASTNode* new_node(NodeType type) 
{
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = type;
    node->left = node->right = node->cond = node->body = NULL;
    return node;
}

ASTNode* parse_expression();
ASTNode* parse_statement();
ASTNode* parse_statements();

void expect_token(TokenType type) 
{
    if (current_token.type == type) 
    {
        get_next_token();
    } else 
    {
        fprintf(stderr, "Error: Unexpected token '%s'\n", current_token.text);
        exit(1);
    }
}

ASTNode* parse_factor() 
{
    ASTNode* node;
    if (current_token.type == TOKEN_IDENTIFIER) 
    {
        node = new_node(NODE_IDENTIFIER);
        strcpy(node->value, current_token.text);
        get_next_token();
    }else if (current_token.type == TOKEN_NUMBER) 
    {
        node = new_node(NODE_NUMBER);
        strcpy(node->value, current_token.text);
        get_next_token();
    }
    else
    {
        fprintf(stderr, "Error: Expected identifier or number but got '%s'\n", current_token.text);
        exit(1);
    }
    return node;
}
ASTNode* parse_expression()
{
    ASTNode* node = parse_factor();
    while (current_token.type == TOKEN_PLUS || current_token.type == TOKEN_MINUS) 
    {
        ASTNode* binop = new_node(NODE_BINOP);
        binop->left = node;
        strcpy(binop->value, current_token.text);
        get_next_token();
        binop->right = parse_factor();
        node = binop;
    }
    return node;
}

ASTNode* parse_statement() 
{
    ASTNode* node;
    if (current_token.type == TOKEN_INT) 
    {
        get_next_token();
        node = new_node(NODE_VAR_DECL);
        strcpy(node->value, current_token.text);
        expect_token(TOKEN_IDENTIFIER);
        expect_token(TOKEN_SEMICOLON);
    }
    else if (current_token.type == TOKEN_IDENTIFIER)
    {
        node = new_node(NODE_ASSIGN);
        node->left = new_node(NODE_IDENTIFIER);
        strcpy(node->left->value, current_token.text);
        get_next_token();
        expect_token(TOKEN_ASSIGN);
        node->right = parse_expression();
        expect_token(TOKEN_SEMICOLON);
    }
    else if (current_token.type == TOKEN_IF)
    {
        node = new_node(NODE_IF);
        get_next_token();
        expect_token(TOKEN_LPAREN);
        node->cond = parse_expression(); 
        expect_token(TOKEN_EQUAL);
        ASTNode* temp = node->cond;
        node->cond = new_node(NODE_BINOP); 
        node->cond->left = temp;
        strcpy(node->cond->value, "==");
        node->cond->right = parse_expression(); 
        expect_token(TOKEN_RPAREN);
        expect_token(TOKEN_LBRACE);
        node->body = parse_statements();
        expect_token(TOKEN_RBRACE);
    }
    else
    {
        fprintf(stderr, "Error: Unexpected statement starting with '%s'\n", current_token.text);
        exit(1);
    }
    return node;
}

ASTNode* parse_statements() 
{
    ASTNode* node = new_node(NODE_STATEMENTS);
    node->left = parse_statement();
    if (current_token.type != TOKEN_RBRACE && current_token.type != TOKEN_EOF)
    {
        node->right = parse_statements();
    }
    return node;
}

char var_names[100][100];
int var_addrs[100];
int var_count = 0;
int next_mem_addr = 0x10; 
int label_count = 0;

int get_var_addr(char* name)
{
    for (int i = 0; i < var_count; i++)
    {
        if (strcmp(var_names[i], name) == 0) return var_addrs[i];
    }

    for (int i = 0; i < var_count; i++)
    {
        if (strcmp(var_names[i], name) == 0) return var_addrs[i];
    }
    fprintf(stderr, "Error: Undefined variable '%s'\n", name);
    exit(1);
}

void generate_code(ASTNode* node) 
{
    if (!node) return;

    switch (node->type)
    {
        case NODE_STATEMENTS:
            generate_code(node->left);
            generate_code(node->right);
            break;
        case NODE_VAR_DECL:
            strcpy(var_names[var_count], node->value);
            var_addrs[var_count] = next_mem_addr++;
            var_count++;
            break;
        case NODE_ASSIGN:
            if (node->right->type == NODE_NUMBER)
            {
                printf("LDI %s\n", node->right->value);
            }
            else if (node->right->type == NODE_IDENTIFIER)
            {
                printf("LDA 0x%X ; Load %s\n", get_var_addr(node->right->value), node->right->value);
            }
            else if (node->right->type == NODE_BINOP)
            {
                ASTNode* binop = node->right;
                printf("LDA 0x%X ; Load %s\n", get_var_addr(binop->left->value), binop->left->value);
                if (strcmp(binop->value, "+") == 0)
                {
                    printf("ADD 0x%X ; Add %s\n", get_var_addr(binop->right->value), binop->right->value);
                }
                else if (strcmp(binop->value, "-") == 0)
                {
                    printf("SUB 0x%X ; Subtract %s\n", get_var_addr(binop->right->value), binop->right->value);
                }
            }
            printf("STA 0x%X ; Store %s\n", get_var_addr(node->left->value), node->left->value);
            break;

        case NODE_IF: {
            int l1 = label_count++;
            int l2 = label_count++;

            printf("LDA 0x%X ; Load %s for comparison\n", get_var_addr(node->cond->left->value), node->cond->left->value);
            printf("CMP 0x%X ; Compare with %s\n", get_var_addr(node->cond->right->value), node->cond->right->value);
            printf("JZ L%d\n", l1);
            printf("JMP L%d\n", l2);
            printf("L%d:\n", l1);
            generate_code(node->body);
            printf("L%d:\n", l2);
            break;
        }
        default:
            break;
    }
}

int main(int argc, char* argv[]) 
{
    if (argc < 2) 
    {
        fprintf(stderr, "Usage: %s <filename.sl>\n", argv[0]);
        exit(1);
    }

    source_file = fopen(argv[1], "r");
    if (!source_file) {
        perror("Error opening file");
        exit(1);
    }
    get_next_token();
    ASTNode* root = parse_statements();
    generate_code(root);
    printf("HLT\n"); 
    fclose(source_file);
    return 0;
}