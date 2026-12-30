
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROD 50
#define MAX_RHS 50
#define MAX_NT 26

typedef struct {
    char esquerda;
    char direita[MAX_RHS];
} Producao;

typedef struct {
    char inicial;
    int quantidade;
    Producao producoes[MAX_PROD];
} Gramatica;

// Verifica se o caractere e um nao terminal
int ehNaoTerminal(char c) {
    return c >= 'A' && c <= 'Z';
}

// Verifica se existe producao para determinado simbolo
int possuiProducao(Gramatica *g, char simbolo) {
    int i;

    for (i = 0; i < g->quantidade; i++) {
        if (g->producoes[i].esquerda == simbolo) {
            return 1;
        }
    }

    return 0;
}

// ETAPA 1: Verificacao de producoes vazias
int verificaProducoesVazias(Gramatica *g) {
    int i, j;

    for (i = 0; i < g->quantidade; i++) {

        if (strcmp(g->producoes[i].direita, "#") == 0) {

            // O epsilon so pode permanecer no simbolo inicial
            if (g->producoes[i].esquerda != g->inicial) {
                return 0;
            }

            // O simbolo inicial nao pode aparecer no lado direito
            for (j = 0; j < g->quantidade; j++) {

                if (strchr(g->producoes[j].direita, g->inicial) != NULL) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

// ETAPA 2: Verificacao de producoes unitarias
int verificaProducoesUnitarias(Gramatica *g) {
    int i;

    for (i = 0; i < g->quantidade; i++) {

        char *rhs = g->producoes[i].direita;

        if (strlen(rhs) == 1 && ehNaoTerminal(rhs[0])) {
            return 0;
        }
    }

    return 1;
}

// ETAPA 3: Verificacao de simbolos inuteis
int verificaSimbolosUteis(Gramatica *g) {

    int produtivo[MAX_NT] = {0};
    int alcancavel[MAX_NT] = {0};

    int mudou;
    int i, j;

    // Verificacao dos simbolos produtivos
    do {
        mudou = 0;

        for (i = 0; i < g->quantidade; i++) {

            char A = g->producoes[i].esquerda;
            char *rhs = g->producoes[i].direita;

            int podeGerar = 1;

            if (strcmp(rhs, "#") != 0) {

                for (j = 0; rhs[j] != '\0'; j++) {

                    char c = rhs[j];

                    if (ehNaoTerminal(c) && !produtivo[c - 'A']) {
                        podeGerar = 0;
                        break;
                    }
                }
            }

            if (podeGerar && !produtivo[A - 'A']) {
                produtivo[A - 'A'] = 1;
                mudou = 1;
            }
        }

    } while (mudou);

    // Verifica se o simbolo inicial e produtivo
    if (!produtivo[g->inicial - 'A']) {
        return 0;
    }

    // Verificacao dos simbolos alcancaveis
    alcancavel[g->inicial - 'A'] = 1;

    do {
        mudou = 0;

        for (i = 0; i < g->quantidade; i++) {

            char A = g->producoes[i].esquerda;

            if (alcancavel[A - 'A']) {

                char *rhs = g->producoes[i].direita;

                for (j = 0; rhs[j] != '\0'; j++) {

                    char c = rhs[j];

                    if (ehNaoTerminal(c) && !alcancavel[c - 'A']) {
                        alcancavel[c - 'A'] = 1;
                        mudou = 1;
                    }
                }
            }
        }

    } while (mudou);

    // Verifica todos os nao terminais declarados
    for (i = 0; i < MAX_NT; i++) {

        if (possuiProducao(g, 'A' + i)) {

            if (!produtivo[i] || !alcancavel[i]) {
                return 0;
            }
        }
    }

    // Verifica referencias sem producao correspondente
    for (i = 0; i < g->quantidade; i++) {

        char *rhs = g->producoes[i].direita;

        for (j = 0; rhs[j] != '\0'; j++) {

            char c = rhs[j];

            if (ehNaoTerminal(c)) {

                if (!possuiProducao(g, c) ||
                    !produtivo[c - 'A'] ||
                    !alcancavel[c - 'A']) {

                    return 0;
                }
            }
        }
    }

    return 1;
}

// Exibe a gramatica informada
void mostrarGramatica(Gramatica *g) {
    int i;

    printf("\nGramatica informada:\n");

    for (i = 0; i < g->quantidade; i++) {

        printf("%c -> %s\n",
               g->producoes[i].esquerda,
               g->producoes[i].direita);
    }
}

// Executa as verificacoes na nova ordem
void executarVerificacoes(Gramatica *g) {

    printf("\n===== RESULTADO DAS VERIFICACOES =====\n");

    printf("\nEtapa 1 - Producoes vazias:\n");

    if (verificaProducoesVazias(g)) {
        printf("APROVADO: nao existem producoes vazias indevidas.\n");
    } else {
        printf("REPROVADO: existem producoes vazias indevidas.\n");
    }

    printf("\nEtapa 2 - Producoes unitarias:\n");

    if (verificaProducoesUnitarias(g)) {
        printf("APROVADO: nao existem producoes unitarias.\n");
    } else {
        printf("REPROVADO: existem producoes unitarias.\n");
    }

    printf("\nEtapa 3 - Simbolos inuteis:\n");

    if (verificaSimbolosUteis(g)) {
        printf("APROVADO: nao existem simbolos inuteis.\n");
    } else {
        printf("REPROVADO: existem simbolos inuteis.\n");
    }
}


// Leitura da gramatica
void lerGramatica(Gramatica *g) {

    int i;
    int quantidadeLinhas;
    int c;

    char linha[256];
    char *alternativa;
    char *inicio;
    char *fim;

    g->quantidade = 0;

    printf("Digite o simbolo inicial: ");
    scanf(" %c", &g->inicial);

    printf("Quantidade de producoes (linhas): ");
    scanf("%d", &quantidadeLinhas);

    // Limpa o restante da linha do teclado
    while ((c = getchar()) != '\n' && c != EOF);

    if (quantidadeLinhas < 1 || quantidadeLinhas > MAX_PROD) {
        printf("Quantidade invalida!\n");
        return;
    }

    for (i = 0; i < quantidadeLinhas; i++) {

        char esquerda;

        printf("\nProducao %d\n", i + 1);

        printf("Lado esquerdo: ");
        scanf(" %c", &esquerda);

        // Limpa o restante da linha
        while ((c = getchar()) != '\n' && c != EOF);

        printf("Lado direito (# para epsilon): ");

        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            printf("Erro na leitura!\n");
            g->quantidade = 0;
            return;
        }

        // Separa as alternativas pelo caractere |
        alternativa = strtok(linha, "|");

        while (alternativa != NULL) {

            // Remove espacos do inicio
            inicio = alternativa;

            while (isspace((unsigned char)*inicio)) {
                inicio++;
            }

            // Remove espacos do final
            fim = inicio + strlen(inicio);

            while (fim > inicio &&
                   isspace((unsigned char)*(fim - 1))) {
                fim--;
            }

            *fim = '\0';

            // Verifica se a alternativa nao esta vazia
            if (*inicio == '\0') {
                printf("Alternativa vazia!\n");
                g->quantidade = 0;
                return;
            }

            // Verifica o tamanho da producao
            if (strlen(inicio) >= MAX_RHS) {
                printf("Producao muito longa!\n");
                g->quantidade = 0;
                return;
            }

            // Verifica o limite de producoes
            if (g->quantidade >= MAX_PROD) {
                printf("Limite de producoes excedido!\n");
                g->quantidade = 0;
                return;
            }

            // Armazena cada alternativa separadamente
            g->producoes[g->quantidade].esquerda = esquerda;

            strcpy(
                g->producoes[g->quantidade].direita,
                inicio
            );

            g->quantidade++;

            alternativa = strtok(NULL, "|");
        }
    }
}


// Exibe a definicao formal da gramatica G = {V, T, P, S}
void mostrarDefinicao(Gramatica *g) {

    int V[MAX_NT] = {0};
    int T[256] = {0};
    int i, j;
    int primeiro;

    // Identifica os nao terminais pelo lado esquerdo
    for (i = 0; i < g->quantidade; i++) {
        char c = g->producoes[i].esquerda;

        if (ehNaoTerminal(c)) {
            V[c - 'A'] = 1;
        }
    }

    // Identifica os terminais pelo lado direito
    for (i = 0; i < g->quantidade; i++) {

        char *rhs = g->producoes[i].direita;

        if (strcmp(rhs, "#") != 0) {

            for (j = 0; rhs[j] != '\0'; j++) {

                char c = rhs[j];

                if (!ehNaoTerminal(c)) {
                    T[(unsigned char)c] = 1;
                }
            }
        }
    }

    printf("\n===== DEFINICAO FORMAL DA GRAMATICA =====\n");

    printf("\nG = {V, T, P, S}\n");

    // Exibe V
    printf("\nV = {");
    primeiro = 1;

    for (i = 0; i < MAX_NT; i++) {

        if (V[i]) {

            if (!primeiro) printf(", ");

            printf("%c", 'A' + i);
            primeiro = 0;
        }
    }

    printf("}\n");

    // Exibe T
    printf("T = {");
    primeiro = 1;

    for (i = 0; i < 256; i++) {

        if (T[i]) {

            if (!primeiro) printf(", ");

            printf("%c", i);
            primeiro = 0;
        }
    }

    printf("}\n");

    // Exibe P
    printf("P = {\n");

    for (i = 0; i < g->quantidade; i++) {

        printf("    %c -> %s", 
               g->producoes[i].esquerda,
               g->producoes[i].direita);

        if (i < g->quantidade - 1) {
            printf(",");
        }

        printf("\n");
    }

    printf("}\n");

    // Exibe S
    printf("S = %c\n", g->inicial);
}

// Testes automatizados
void teste(int numero, char *nome,
           char inicial, Producao p[], int qtd) {

    Gramatica g;
    int i;

    g.inicial = inicial;
    g.quantidade = qtd;

    for (i = 0; i < qtd; i++) {
        g.producoes[i] = p[i];
    }

    printf("\n==================================");
    printf("\nTESTE %d: %s", numero, nome);

    mostrarGramatica(&g);
    mostrarDefinicao(&g);
    executarVerificacoes(&g);
}

// Funcao principal
int main() {

    int opcao;

    printf("VERIFICADOR DE SIMPLIFICACAO DE GRAMATICAS\n");
    printf("UTFPR - CAMPUS PONTA GROSSA\n");

    printf("\n1 - Informar uma gramatica");
    printf("\n2 - Executar os 10 testes");
    printf("\nEscolha: ");

    scanf("%d", &opcao);

    if (opcao == 1) {

        Gramatica g;

        lerGramatica(&g);

        if (g.quantidade > 0) {
            mostrarGramatica(&g);
            mostrarDefinicao(&g);
            executarVerificacoes(&g);
        }

    } else if (opcao == 2) {

        Producao t1[] = {
            {'S', "aA"},
            {'A', "b"}
        };

        Producao t2[] = {
            {'S', "a"},
            {'A', "b"}
        };

        Producao t3[] = {
            {'S', "aA"},
            {'A', "A"}
        };

        Producao t4[] = {
            {'S', "#"}
        };

        Producao t5[] = {
            {'S', "a"},
            {'A', "#"}
        };

        Producao t6[] = {
            {'S', "A"},
            {'A', "a"}
        };

        Producao t7[] = {
            {'S', "aA"},
            {'A', "bB"},
            {'B', "c"}
        };

        Producao t8[] = {
            {'S', "a"},
            {'S', "A"}, 
            {'A', "b"}
        };

        Producao t9[] = {
            {'S', "a"},
            {'S', "#"}
        };

        Producao t10[] = {
            {'S', "aA"},
            {'A', "b"},
            {'B', "c"},
            {'B', "A"}
        };

        teste(1, "Gramatica valida", 'S', t1, 2);
        teste(2, "Simbolo inacessivel", 'S', t2, 2);
        teste(3, "Simbolo nao produtivo", 'S', t3, 2);
        teste(4, "Epsilon no inicial", 'S', t4, 1);
        teste(5, "Epsilon em outro simbolo", 'S', t5, 2);
        teste(6, "Producao unitaria", 'S', t6, 2);
        teste(7, "Varios simbolos uteis", 'S', t7, 3);
        teste(8, "Simbolos uteis e unitaria", 'S', t8, 3);
        teste(9, "Inicial com epsilon", 'S', t9, 2);
        teste(10, "Inacessivel e unitaria", 'S', t10, 4);

    } else {

        printf("Opcao invalida!\n");
    }

    return 0;
}
//Obs: foram usadas ferramentas de IA (ClaudeCode e ChatGPT) para o auxílio na construção do código, mas
//a versão final foi revisada e adaptada conforme a necessidade do projeto.