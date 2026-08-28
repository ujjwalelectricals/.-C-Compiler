#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Token Types
typedef enum {
    TOKEN_INT,
    TOKEN_MAIN,
    TOKEN_RETURN,
    TOKEN_NUMBER,
    TOKEN_LPAREN,   // (
    TOKEN_RPAREN,   // )
    TOKEN_LBRACE,   // {
    TOKEN_RBRACE,   // }
    TOKEN_SEMICOLON, // ;
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    int value; // Only used if token is TOKEN_NUMBER
} Token;

// Global Lexer state
char *src;
int pos = 0;

// Lexer function: Gets the next token from source code
Token next_token() {
    while (src[pos] != '\0') {
        // Skip whitespace
        if (isspace(src[pos])) {
            pos++;
            continue;
        }

        // Single character tokens
        if (src[pos] == '(') { pos++; return (Token){TOKEN_LPAREN, 0}; }
        if (src[pos] == ')') { pos++; return (Token){TOKEN_RPAREN, 0}; }
        if (src[pos] == '{') { pos++; return (Token){TOKEN_LBRACE, 0}; }
        if (src[pos] == '}') { pos++; return (Token){TOKEN_RBRACE, 0}; }
        if (src[pos] == ';') { pos++; return (Token){TOKEN_SEMICOLON, 0}; }

        // Number tokens
        if (isdigit(src[pos])) {
            int val = 0;
            while (isdigit(src[pos])) {
                val = val * 10 + (src[pos] - '0');
                pos++;
            }
            return (Token){TOKEN_NUMBER, val};
        }

        // Keyword tokens (int, main, return)
        if (isalpha(src[pos])) {
            int start = pos;
            while (isalnum(src[pos])) pos++;
            int len = pos - start;

            if (len == 3 && strncmp(&src[start], "int", 3) == 0) return (Token){TOKEN_INT, 0};
            if (len == 4 && strncmp(&src[start], "main", 4) == 0) return (Token){TOKEN_MAIN, 0};
            if (len == 6 && strncmp(&src[start], "return", 6) == 0) return (Token){TOKEN_RETURN, 0};
        }

        printf("Lexer error: unexpected character '%c'\n", src[pos]);
        exit(1);
    }
    return (Token){TOKEN_EOF, 0};
}

// Code Generator: Parses tokens and emits x86_64 Assembly instructions
void compile() {
    Token t = next_token();
    if (t.type != TOKEN_INT) { printf("Expected 'int'\n"); exit(1); }

    t = next_token();
    if (t.type != TOKEN_MAIN) { printf("Expected 'main'\n"); exit(1); }

    t = next_token();
    if (t.type != TOKEN_LPAREN) { printf("Expected '(' after main\n"); exit(1); }

    t = next_token();
    if (t.type != TOKEN_RPAREN) { printf("Expected ')'\n"); exit(1); }

    t = next_token();
    if (t.type != TOKEN_LBRACE) { printf("Expected '{'\n"); exit(1); }

    t = next_token();
    if (t.type != TOKEN_RETURN) { printf("Expected 'return'\n"); exit(1); }

    t = next_token();
    if (t.type != TOKEN_NUMBER) { printf("Expected return integer value\n"); exit(1); }
    int returnValue = t.value;

    t = next_token();
    if (t.type != TOKEN_SEMICOLON) { printf("Expected ';'\n"); exit(1); }

    t = next_token();
    if (t.type != TOKEN_RBRACE) { printf("Expected '}'\n"); exit(1); }

    // Output valid x86_64 assembly code
    printf("\n--- Generated x86_64 Assembly Code ---\n");
    printf(".globl main\n");
    printf("main:\n");
    printf("    movl $%d, %%eax\n", returnValue);
    printf("    ret\n");
    printf("--------------------------------------\n");
}

int main() {
    // Sample C source code to compile
    src = "int main() { return 42; }";

    printf("Compiling source program:\n%s\n", src);
    compile();

    return 0;
}