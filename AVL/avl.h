#pragma once

#include <stdio.h>
#include <stdlib.h>

extern long long contador_comparacoes;

typedef struct no {
    int chave;
    struct no *esquerda;
    struct no *direita;
    int altura;
} No;

No* criar_no(int chave);
int altura(No *N);
int maior(int a, int b);
int obter_balanceamento(No *N);
No* menor_valor_no(No* no);

No* rotacao_direita(No *y);
No* rotacao_esquerda(No *x);

No* inserir_bst(No* no, int chave);
No* remover_bst(No* raiz, int chave);

No* inserir_avl(No* no, int chave);
No* remover_avl(No* raiz, int chave);

void pre_ordem(No *root);

void limpar_tela(void);
