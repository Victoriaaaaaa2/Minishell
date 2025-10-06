#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

/* ===================== Tokenizer ===================== */
typedef enum {
    TOKEN_NUM, TOKEN_PLUS, TOKEN_MINUS,
    TOKEN_MUL, TOKEN_DIV,
    TOKEN_LPAREN, TOKEN_RPAREN,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    int value;
} Token;

/* ===================== AST 节点定义 ===================== */
typedef enum {
    AST_NUM,
    AST_BINOP
} ASTType;

typedef struct s_ast {
    ASTType type;
    int value;          // 仅用于 AST_NUM
    char op;            // 仅用于 AST_BINOP
    struct s_ast *left;
    struct s_ast *right;
} AST;

/* ===================== Lexer 状态 ===================== */
typedef struct {
    const char *src;
    size_t pos;
    Token current;
} Lexer;

/* ===================== Tokenizer 实现 ===================== */
void next_token(Lexer *lex) {
    const char *s = lex->src;
    while (isspace(s[lex->pos])) lex->pos++;
    char c = s[lex->pos];

    if (c == '\0') {
        lex->current.type = TOKEN_EOF;
        return;
    }

    if (isdigit(c)) {
        int val = 0;
        while (isdigit(s[lex->pos])) {
            val = val * 10 + (s[lex->pos] - '0');
            lex->pos++;
        }
        lex->current.type = TOKEN_NUM;
        lex->current.value = val;
        return;
    }

    switch (c) {
        case '+': lex->current.type = TOKEN_PLUS; break;
        case '-': lex->current.type = TOKEN_MINUS; break;
        case '*': lex->current.type = TOKEN_MUL; break;
        case '/': lex->current.type = TOKEN_DIV; break;
        case '(': lex->current.type = TOKEN_LPAREN; break;
        case ')': lex->current.type = TOKEN_RPAREN; break;
        default:
            printf("Unexpected character: %c\n", c);
            exit(1);
    }
    lex->pos++;
}

/* ===================== AST 创建函数 ===================== */
AST *new_num(int value) {
    AST *node = malloc(sizeof(AST));
    if (!node) {
        perror("malloc");
        exit(1);
    }
    node->type = AST_NUM;
    node->value = value;
    node->left = node->right = NULL;
    return node;
}

AST *new_binop(char op, AST *left, AST *right) {
    AST *node = malloc(sizeof(AST));
    if (!node) {
        perror("malloc");
        exit(1);
    }
    node->type = AST_BINOP;
    node->op = op;
    node->left = left;
    node->right = right;
    return node;
}

/* ===================== Parser 前向声明 ===================== */
AST *parse_expr(Lexer *lex);
AST *parse_term(Lexer *lex);
AST *parse_factor(Lexer *lex);

/* ===================== Parser 实现 ===================== */

// Expr → Term ((‘+’ | ‘-’) Term)*
AST *parse_expr(Lexer *lex) {
    AST *node = parse_term(lex);
    while (lex->current.type == TOKEN_PLUS || lex->current.type == TOKEN_MINUS) {
        char op = (lex->current.type == TOKEN_PLUS) ? '+' : '-';
        next_token(lex);
        AST *rhs = parse_term(lex);
        node = new_binop(op, node, rhs);
    }
    return node;
}

// Term → Factor ((‘*’ | ‘/’) Factor)*
AST *parse_term(Lexer *lex) {
    AST *node = parse_factor(lex);
    while (lex->current.type == TOKEN_MUL || lex->current.type == TOKEN_DIV) {
        char op = (lex->current.type == TOKEN_MUL) ? '*' : '/';
        next_token(lex);
        AST *rhs = parse_factor(lex);
        node = new_binop(op, node, rhs);
    }
    return node;
}

// Factor → NUMBER | '(' Expr ')'
AST *parse_factor(Lexer *lex) {
    if (lex->current.type == TOKEN_NUM) {
        AST *node = new_num(lex->current.value);
        next_token(lex);
        return node;
    } else if (lex->current.type == TOKEN_LPAREN) {
        next_token(lex);
        AST *node = parse_expr(lex);
        if (lex->current.type != TOKEN_RPAREN) {
            printf("Expected ')'\n");
            exit(1);
        }
        next_token(lex);
        return node;
    } else {
        printf("Unexpected token in factor\n");
        exit(1);
    }
}

/* ===================== AST 求值 ===================== */
int eval_ast(AST *node) {
    if (node->type == AST_NUM)
        return node->value;

    int left = eval_ast(node->left);
    int right = eval_ast(node->right);

    switch (node->op) {
        case '+': return left + right;
        case '-': return left - right;
        case '*': return left * right;
        case '/':
            if (right == 0) {
                printf("Error: division by zero\n");
                exit(1);
            }
            return left / right;
        default:
            printf("Unknown operator %c\n", node->op);
            exit(1);
    }
}

/* ===================== AST 释放（递归） ===================== */
void free_ast(AST *node) {
    if (!node) return;
    free_ast(node->left);
    free_ast(node->right);
    free(node);
}

/* ===================== 主函数 ===================== */
int main(void) {
    char input[256];
    printf("Enter expression: ");
    if (!fgets(input, sizeof(input), stdin))
        return 1;

    // 去掉换行符
    input[strcspn(input, "\n")] = '\0';

    Lexer lex = { .src = input, .pos = 0 };
    next_token(&lex);

    AST *root = parse_expr(&lex);
    int result = eval_ast(root);
    printf("Result = %d\n", result);

    free_ast(root);  // ✅ 安全释放内存

    return 0;
}

