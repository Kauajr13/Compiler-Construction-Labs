#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LEXEMA 100

FILE *arquivo;
char caractereAtual;
char lexema[MAX_LEXEMA];
int linha = 1;

// Enum de códigos de token
enum TokenCode {
    T_PROGRAM = 1, T_LABEL, T_VAR, T_PROCEDURE, T_FUNCTION,
    T_BEGIN, T_END, T_IF, T_THEN, T_ELSE, T_WHILE, T_DO,
    T_OR, T_AND, T_DIV, T_NOT,
    T_DOT, T_SEMICOLON, T_COMMA, T_LPAREN, T_RPAREN,
    T_LBRACKET, T_RBRACKET, T_COLON, T_EQUAL, T_DIFF,
    T_GT, T_LT, T_GTE, T_LTE, T_PLUS, T_MINUS,
    T_MULT, T_ASSIGN, T_DOTDOT, T_COMMENT_BEGIN, T_COMMENT_END,
    T_READ, T_WRITE, T_INTEGER, T_BOOLEAN,
    T_IDENTIFICADOR = 100, T_NUMERO = 101,
    T_DESCONHECIDO = -1
};

// Tabela de palavras-chave e símbolos
struct TokenMap {
    const char *palavra;
    int codigo;
} tabelaTokens[] = {
    {"PROGRAM", T_PROGRAM}, {"LABEL", T_LABEL}, {"VAR", T_VAR},
    {"PROCEDURE", T_PROCEDURE}, {"FUNCTION", T_FUNCTION},
    {"BEGIN", T_BEGIN}, {"END", T_END}, {"IF", T_IF},
    {"THEN", T_THEN}, {"ELSE", T_ELSE}, {"WHILE", T_WHILE},
    {"DO", T_DO}, {"OR", T_OR}, {"AND", T_AND}, {"DIV", T_DIV},
    {"NOT", T_NOT}, {"READ", T_READ}, {"WRITE", T_WRITE},
    {"INTEGER", T_INTEGER}, {"BOOLEAN", T_BOOLEAN},
    {".", T_DOT}, {";", T_SEMICOLON}, {",", T_COMMA},
    {"(", T_LPAREN}, {")", T_RPAREN}, {"[", T_LBRACKET}, {"]", T_RBRACKET},
    {":", T_COLON}, {"=", T_EQUAL}, {"<>", T_DIFF},
    {">", T_GT}, {"<", T_LT}, {">=", T_GTE}, {"<=", T_LTE},
    {"+", T_PLUS}, {"-", T_MINUS}, {"*", T_MULT},
    {":=", T_ASSIGN}, {"..", T_DOTDOT}, {"(*", T_COMMENT_BEGIN}, {"*)", T_COMMENT_END}
};

int tabelaTamanho = sizeof(tabelaTokens) / sizeof(tabelaTokens[0]);

// PROXIMO
char PROXIMO() {
    int c = fgetc(arquivo);
    if (c == '\n') linha++;
    caractereAtual = toupper(c);
    return caractereAtual;
}

// CODIGO
int CODIGO(const char *lex) {
    for (int i = 0; i < tabelaTamanho; i++) {
        if (strcmp(lex, tabelaTokens[i].palavra) == 0) {
            return tabelaTokens[i].codigo;
        }
    }
    if (isalpha(lex[0])) return T_IDENTIFICADOR;
    if (isdigit(lex[0])) return T_NUMERO;
    return T_DESCONHECIDO;
}

// ERRO
void ERRO(const char *msg) {
    fprintf(stderr, "Erro léxico (linha %d): %s\n", linha, msg);
}

// ANALISADOR LEXICO
void analisadorLexico() {
    while ((caractereAtual = PROXIMO()) != EOF) {
        int i = 0;
        memset(lexema, 0, MAX_LEXEMA);

        // Ignorar espaços
        while (isspace(caractereAtual)) {
            caractereAtual = PROXIMO();
        }

        // Identificador ou palavra-chave
        if (isalpha(caractereAtual)) {
            do {
                lexema[i++] = caractereAtual;
                caractereAtual = PROXIMO();
            } while (isalnum(caractereAtual));
            ungetc(caractereAtual, arquivo);
            printf("Lexema: %s | Código: %d\n", lexema, CODIGO(lexema));
        }

        // Número
        else if (isdigit(caractereAtual)) {
            do {
                lexema[i++] = caractereAtual;
                caractereAtual = PROXIMO();
            } while (isdigit(caractereAtual));
            ungetc(caractereAtual, arquivo);
            printf("Número: %s | Código: %d\n", lexema, CODIGO(lexema));
        }

        // Comentários tipo (* *)
        else if (caractereAtual == '(') {
            char prox = PROXIMO();
            if (prox == '*') {
                printf("Início de comentário: (* | Código: %d\n", CODIGO("(*"));
                while (1) {
                    caractereAtual = PROXIMO();
                    if (caractereAtual == '*') {
                        if (PROXIMO() == ')') {
                            printf("Fim de comentário: *) | Código: %d\n", CODIGO("*)"));
                            break;
                        }
                    }
                    if (caractereAtual == EOF) {
                        ERRO("Comentário não fechado");
                        return;
                    }
                }
            } else {
                ungetc(prox, arquivo);
                lexema[0] = '(';
                printf("Símbolo: %s | Código: %d\n", lexema, CODIGO(lexema));
            }
        }

        // Operadores compostos
        else if (caractereAtual == ':' || caractereAtual == '<' || caractereAtual == '>' || caractereAtual == '.') {
            lexema[i++] = caractereAtual;
            char prox = PROXIMO();
            if ((caractereAtual == ':' && prox == '=') ||
                (caractereAtual == '<' && prox == '>') ||
                (caractereAtual == '<' && prox == '=') ||
                (caractereAtual == '>' && prox == '=') ||
                (caractereAtual == '.' && prox == '.')) {
                lexema[i++] = prox;
            } else {
                ungetc(prox, arquivo);
            }
            lexema[i] = '\0';
            printf("Símbolo: %s | Código: %d\n", lexema, CODIGO(lexema));
        }

        // Operadores simples
        else if (caractereAtual == '+' || caractereAtual == '-' || caractereAtual == '*' ||
                 caractereAtual == '=' || caractereAtual == ';' || caractereAtual == ',' ||
                 caractereAtual == ')' || caractereAtual == '[' || caractereAtual == ']') {
            lexema[0] = caractereAtual;
            lexema[1] = '\0';
            printf("Símbolo: %s | Código: %d\n", lexema, CODIGO(lexema));
        }

        // Caractere inválido
        else if (caractereAtual != EOF) {
            char invalido[2] = {caractereAtual, '\0'};
            ERRO(invalido);
        }
    }
}

// MAIN
// MAIN ATUALIZADA
int main(int argc, char *argv[]) {
    // Verifica se o usuário passou o nome do arquivo
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <caminho_do_arquivo>\n", argv[0]);
        return 1;
    }

    // Abre o arquivo passado como argumento (argv[1])
    arquivo = fopen(argv[1], "r");

    if (!arquivo) {
        fprintf(stderr, "Erro ao abrir o arquivo: %s\n", argv[1]);
        return 1;
    }

    printf("Iniciando analise do arquivo: %s\n", argv[1]);
    printf("--------------------------------------------------\n");

    analisadorLexico();

    printf("--------------------------------------------------\n");
    printf("Analise concluida.\n");

    fclose(arquivo);
    return 0;
}
