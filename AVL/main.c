#include "avl.h"
#include <time.h>
#include <locale.h>

#define TAMANHO 10000

int main() {
    limpar_tela();
    setlocale(LC_ALL, "Portuguese");
    srand((unsigned int)time(NULL));

    No *raiz_bst = NULL;
    No *raiz_avl = NULL;

    printf("\033[94m");
    printf("===========================================================================\n");
    printf("                     TRABALHO ESTRUTURAS DE DADOS                      \n");
    printf("      Laboratorio de Desempenho: Remocao em BST vs AVL (%d nos)\n", TAMANHO);
    printf("===========================================================================\n\n");
    printf("\033[97m");

    printf("\033[33m[Passo 1]\033[97m Gerando vetor com %d numeros aleatorios unicos...\n", TAMANHO);
    int *dados = (int*) malloc(TAMANHO * sizeof(int));
    if (dados == NULL) {
        printf("\033[31mErro ao alocar vetor de dados.\033[0m\n");
        return 1;
    }

    for (int i = 0; i < TAMANHO; i++) {
        dados[i] = i + 1;
    }
    for (int i = TAMANHO - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = dados[i];
        dados[i] = dados[j];
        dados[j] = temp;
    }
    contador_comparacoes = 0;

    printf("\033[33m[Passo 2]\033[97m Inserindo elementos nas arvores BST e AVL...\n");
    for (int i = 0; i < TAMANHO; i++) {
        raiz_bst = inserir_bst(raiz_bst, dados[i]);
        raiz_avl = inserir_avl(raiz_avl, dados[i]);
    }
    printf("          Carga concluida! Altura final da AVL: %d\n\n", altura(raiz_avl));

    printf("\033[33m[Passo 3]\033[97m Executando remocao total na BST...\n");
    contador_comparacoes = 0;
    clock_t inicio_bst = clock();

    for (int i = 0; i < TAMANHO; i++) {
        raiz_bst = remover_bst(raiz_bst, dados[i]);
    }

    clock_t fim_bst = clock();
    double tempo_bst = ((double)(fim_bst - inicio_bst)) / CLOCKS_PER_SEC;

    printf("   -> Tempo total BST:        %.6f segundos\n", tempo_bst);
    printf("   -> Comparacoes na BST:     %lld\n\n", contador_comparacoes);

    printf("\033[33m[Passo 4]\033[97m Executando remocao total na AVL...\n");
    contador_comparacoes = 0;
    clock_t inicio_avl = clock();

    for (int i = 0; i < TAMANHO; i++) {
        raiz_avl = remover_avl(raiz_avl, dados[i]);
    }

    clock_t fim_avl = clock();
    double tempo_avl = ((double)(fim_avl - inicio_avl)) / CLOCKS_PER_SEC;

    printf("   -> Tempo total AVL:        %.6f segundos\n", tempo_avl);
    printf("   -> Comparacoes na AVL:     %lld\n\n", contador_comparacoes);

    printf("\033[33m[Passo 1]\033[97m Validando esvaziamento das arvores...\n");
    if (raiz_bst == NULL && raiz_avl == NULL) {
        printf("   \033[92m[SUCESSO]\033[97m Ambas as arvores foram completamente esvaziadas (NULL)!\n");
    } else {
        printf("   \033[31m[ERRO]\033[97m Falha na logica de remocao!\n");
        if (raiz_bst != NULL) printf("          - A raiz da BST ainda contem elementos.\n");
        if (raiz_avl != NULL) printf("          - A raiz da AVL ainda contem elementos.\n");
    }

    printf("\n");
    printf("\033[94m");
    printf("===========================================================================\n");
    printf("\033[97m"); printf("\033[0m");

    free(dados);
    return 0;
}
