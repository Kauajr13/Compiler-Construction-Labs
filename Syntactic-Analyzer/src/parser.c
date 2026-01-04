/* 
 * Nome: Kauã Jr
 * Compilador: GCC (g++)
 * Sistema operacional testado: Ubuntu 22.04
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN 100

char simbolo[MAX_TOKEN];
int linha = 1;
FILE *fonte;

// Declarações antecipadas
void programa();
void bloco();
void parte_declaracoes_variaveis();
void declaracao_variaveis();
void lista_identificadores();
void parte_declaracoes_subrotinas();
void declaracao_procedimento();
void declaracao_funcao();
void parametros_formais();
void secao_parametros_formais();
void comando_composto();
void comando();
void comando_sem_rotulo();
void atribuicao();
void chamada_procedimento();
void comando_condicional();
void comando_repetitivo();
void lista_expressoes();
void expressao();
void expressao_simples();
void termo();
void fator();
void variavel();
void chamada_funcao();
void casa(const char *esperado);
void ERRO(const char *msg);
void PROXIMO();
void normaliza_token(char *s);
int e_palavra_reservada(const char *s);

void casa(const char *esperado) {
    if (strcmp(simbolo, esperado) == 0) {
        PROXIMO();
    } else {
        char msg[256];
        sprintf(msg, "Esperado '%s', encontrado '%s'", esperado, simbolo);
        ERRO(msg);
    }
}

void programa() {
    casa("program");
    casa("ident");
    casa(";");
    bloco();
    casa(".");
}

void bloco() {
    if (strcmp(simbolo, "var") == 0)
        parte_declaracoes_variaveis();
    if (strcmp(simbolo, "procedure") == 0 || strcmp(simbolo, "function") == 0)
        parte_declaracoes_subrotinas();
    comando_composto();
}

void parte_declaracoes_variaveis() {
    casa("var");
    declaracao_variaveis();

    while (strcmp(simbolo, ";") == 0) {
        casa(";");
        if (strcmp(simbolo, "procedure") == 0 || strcmp(simbolo, "function") == 0 || strcmp(simbolo, "begin") == 0)
            break;
        declaracao_variaveis();
    }
}

void declaracao_variaveis() {
    lista_identificadores();
    casa(":");
    casa("ident");
}

void lista_identificadores() {
    casa("ident");
    while (strcmp(simbolo, ",") == 0) {
        casa(",");
        casa("ident");
    }
}

void parte_declaracoes_subrotinas() {
    while (strcmp(simbolo, "procedure") == 0 || strcmp(simbolo, "function") == 0) {
        if (strcmp(simbolo, "procedure") == 0)
            declaracao_procedimento();
        else
            declaracao_funcao();
        casa(";");
    }
}

void declaracao_procedimento() {
    casa("procedure");
    casa("ident");
    if (strcmp(simbolo, "(") == 0)
        parametros_formais();
    casa(";");
    bloco();
}

void declaracao_funcao() {
    casa("function");
    casa("ident");
    if (strcmp(simbolo, "(") == 0)
        parametros_formais();
    casa(":");
    casa("ident");
    casa(";");
    bloco();
}

void parametros_formais() {
    casa("(");
    secao_parametros_formais();
    while (strcmp(simbolo, ";") == 0) {
        casa(";");
        secao_parametros_formais();
    }
    casa(")");
}

void secao_parametros_formais() {
    if (strcmp(simbolo, "var") == 0)
        casa("var");
    lista_identificadores();
    casa(":");
    casa("ident");
}

void comando_composto() {
    casa("begin");
    if (strcmp(simbolo, "end") != 0)
        comando();
    while (strcmp(simbolo, ";") == 0) {
        casa(";");
        if (strcmp(simbolo, "end") == 0) break;
        comando();
    }
    casa("end");
}

void comando() {
    if (isdigit(simbolo[0])) {
        casa("numero");
        casa(":");
    }
    comando_sem_rotulo();
}

void comando_sem_rotulo() {
    if (strcmp(simbolo, "ident") == 0) {
        casa("ident");
        if (strcmp(simbolo, ":=") == 0) {
            casa(":=");
            expressao();
        } else if (strcmp(simbolo, "(") == 0) {
            casa("(");
            lista_expressoes();
            casa(")");
        }
        return;
    }

    if (strcmp(simbolo, "begin") == 0) {
        comando_composto();
        return;
    }

    if (strcmp(simbolo, "if") == 0) {
        comando_condicional();
        return;
    }

    if (strcmp(simbolo, "while") == 0) {
        comando_repetitivo();
        return;
    }

    if (strcmp(simbolo, "read") == 0) {
        casa("read");
        casa("(");
        lista_identificadores();  // Ex: read(n, x)
        casa(")");
        return;
    }

    if (strcmp(simbolo, "write") == 0) {
        casa("write");
        casa("(");
        lista_expressoes();  // Ex: write(x + y)
        casa(")");
        return;
    }

    ERRO("Comando inválido");
}




void comando_condicional() {
    casa("if");
    expressao();
    casa("then");
    comando_sem_rotulo();
    if (strcmp(simbolo, "else") == 0) {
        casa("else");
        comando_sem_rotulo();
    }
}

void comando_repetitivo() {
    casa("while");
    expressao();
    casa("do");
    comando_sem_rotulo();
}

void lista_expressoes() {
    expressao();
    while (strcmp(simbolo, ",") == 0) {
        casa(",");
        expressao();
    }
}

void expressao() {
    expressao_simples();
    if (strcmp(simbolo, "=") == 0 || strcmp(simbolo, "<>") == 0 ||
        strcmp(simbolo, "<") == 0 || strcmp(simbolo, "<=") == 0 ||
        strcmp(simbolo, ">=") == 0 || strcmp(simbolo, ">") == 0) {
        PROXIMO();
        expressao_simples();
    }
}

void expressao_simples() {
    if (strcmp(simbolo, "+") == 0 || strcmp(simbolo, "-") == 0)
        PROXIMO();
    termo();
    while (strcmp(simbolo, "+") == 0 || strcmp(simbolo, "-") == 0 || strcmp(simbolo, "or") == 0) {
        PROXIMO();
        termo();
    }
}

void termo() {
    fator();
    while (strcmp(simbolo, "*") == 0 || strcmp(simbolo, "div") == 0 || strcmp(simbolo, "and") == 0) {
        PROXIMO();
        fator();
    }
}

void fator() {
    if (strcmp(simbolo, "ident") == 0) {
        PROXIMO();
        if (strcmp(simbolo, "(") == 0) {
            PROXIMO();
            lista_expressoes();
            casa(")");
        }
    } else if (strcmp(simbolo, "numero") == 0) {
        PROXIMO();
    } else if (strcmp(simbolo, "(") == 0) {
        casa("(");
        expressao();
        casa(")");
    } else if (strcmp(simbolo, "not") == 0) {
        PROXIMO();
        fator();
    } else {
        ERRO("Fator inválido");
    }
}

void PROXIMO() {
    int c, c2, i = 0;
    do {
        c = fgetc(fonte);
        if (c == '\n') linha++;
    } while (isspace(c));

    if (c == EOF) {
        simbolo[0] = '\0';
        return;
    }

    if (isalpha(c)) {
        simbolo[i++] = c;
        while (isalnum(c = fgetc(fonte))) {
            simbolo[i++] = c;
        }
        ungetc(c, fonte);
        simbolo[i] = '\0';
        normaliza_token(simbolo);
    } else if (isdigit(c)) {
        simbolo[i++] = c;
        while (isdigit(c = fgetc(fonte))) {
            simbolo[i++] = c;
        }
        ungetc(c, fonte);
        simbolo[i] = '\0';
        strcpy(simbolo, "numero");
    } else {
        simbolo[i++] = c;
        c2 = fgetc(fonte);
        if ((c == ':' && c2 == '=') || 
            (c == '<' && (c2 == '=' || c2 == '>')) || 
            (c == '>' && c2 == '=')) {
            simbolo[i++] = c2;
        } else {
            ungetc(c2, fonte);
        }
        simbolo[i] = '\0';
    }
    printf("TOKEN: %s (linha %d)\n", simbolo, linha);
}

void normaliza_token(char *s) {
    if (!e_palavra_reservada(s)) {
        strcpy(s, "ident");
    }
}

int e_palavra_reservada(const char *s) {
    const char *palavras[] = {
        "program", "var", "procedure", "function", "begin", "end", "if", "then",
        "else", "while", "do", "not", "or", "div", "and", "read", "write"
    };
    for (int i = 0; i < sizeof(palavras)/sizeof(palavras[0]); i++) {
        if (strcmp(s, palavras[i]) == 0)
            return 1;
    }
    return 0;
}

void ERRO(const char *msg) {
    fprintf(stderr, "Erro na linha %d: %s\n", linha, msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <caminho_do_arquivo>\n", argv[0]);
        return 1;
    }

    fonte = fopen(argv[1], "r");
    if (!fonte) {
        fprintf(stderr, "Erro: Nao foi possivel abrir o arquivo '%s'.\n", argv[1]);
        return 1;
    }

    printf("Iniciando analise sintatica de: %s\n", argv[1]);
    printf("-----------------------------------------\n");

    PROXIMO();
    programa();

    printf("-----------------------------------------\n");
    printf("SUCESSO: Programa sintaticamente correto!\n");
    
    fclose(fonte);
    return 0;
}

