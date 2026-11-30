#include "avl.h"

long long contador_comparacoes = 0;

int altura(No *N) {
    if (N == NULL)
        return 0;
    return N->altura;
}

int maior(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}

No* criar_no(int chave) {
    No* no = (No*) malloc(sizeof(No));
    if (no == NULL) {
        printf("\033[91mErro de alocacao de memoria!\033[0m\n");
        exit(1);
    }
    no->chave = chave;
    no->esquerda = NULL;
    no->direita = NULL;
    no->altura = 1;
    return no;
}

No* menor_valor_no(No* no) {
    No* atual = no;
    while (atual && atual->esquerda != NULL) {
        atual = atual->esquerda;
    }
    return atual;
}

No* rotacao_direita(No *y) {
    No *x = y->esquerda;
    No *T2 = x->direita;

    x->direita = y;
    y->esquerda = T2;

    y->altura = maior(altura(y->esquerda), altura(y->direita)) + 1;
    x->altura = maior(altura(x->esquerda), altura(x->direita)) + 1;

    return x;
}

No* rotacao_esquerda(No *x) {
    No *y = x->direita;
    No *T2 = y->esquerda;

    y->esquerda = x;
    x->direita = T2;

    x->altura = maior(altura(x->esquerda), altura(x->direita)) + 1;
    y->altura = maior(altura(y->esquerda), altura(y->direita)) + 1;

    return y;
}

int obter_balanceamento(No *N) {
    if (N == NULL)
        return 0;
    return altura(N->esquerda) - altura(N->direita);
}

No* inserir_bst(No* no, int chave) {
    if (no == NULL)
        return criar_no(chave);

    if (chave < no->chave)
        no->esquerda = inserir_bst(no->esquerda, chave);
    else if (chave > no->chave)
        no->direita = inserir_bst(no->direita, chave);

    return no;
}

No* remover_bst(No* raiz, int chave) {
    if (raiz == NULL)
        return raiz;

    contador_comparacoes++;
    if (chave < raiz->chave) {
        raiz->esquerda = remover_bst(raiz->esquerda, chave);
    } else {
        contador_comparacoes++;
        if (chave > raiz->chave) {
            raiz->direita = remover_bst(raiz->direita, chave);
        } else {

            if (raiz->esquerda == NULL) {
                No *temp = raiz->direita;
                free(raiz);
                return temp;
            } else if (raiz->direita == NULL) {
                No *temp = raiz->esquerda;
                free(raiz);
                return temp;
            }

            No* temp = menor_valor_no(raiz->direita);
            raiz->chave = temp->chave;
            raiz->direita = remover_bst(raiz->direita, temp->chave);
        }
    }
    return raiz;
}

No* inserir_avl(No* no, int chave) {
    if (no == NULL)
        return criar_no(chave);

    if (chave < no->chave)
        no->esquerda = inserir_avl(no->esquerda, chave);
    else if (chave > no->chave)
        no->direita = inserir_avl(no->direita, chave);
    else
        return no;

    no->altura = 1 + maior(altura(no->esquerda), altura(no->direita));

    int balanceamento = obter_balanceamento(no);

    if (balanceamento > 1 && chave < no->esquerda->chave)
        return rotacao_direita(no);

    if (balanceamento < -1 && chave > no->direita->chave)
        return rotacao_esquerda(no);

    if (balanceamento > 1 && chave > no->esquerda->chave) {
        no->esquerda = rotacao_esquerda(no->esquerda);
        return rotacao_direita(no);
    }

    if (balanceamento < -1 && chave < no->direita->chave) {
        no->direita = rotacao_direita(no->direita);
        return rotacao_esquerda(no);
    }

    return no;
}

No* remover_avl(No* raiz, int chave) {
    if (raiz == NULL)
        return raiz;

    contador_comparacoes++;
    if (chave < raiz->chave) {
        raiz->esquerda = remover_avl(raiz->esquerda, chave);
    } else {
        contador_comparacoes++;
        if (chave > raiz->chave) {
            raiz->direita = remover_avl(raiz->direita, chave);
        } else {
            if ((raiz->esquerda == NULL) || (raiz->direita == NULL)) {
                No *temp = raiz->esquerda ? raiz->esquerda : raiz->direita;

                if (temp == NULL){
                    temp = raiz;
                    raiz = NULL;
                } else {
                    *raiz = *temp;
                }
                free(temp);
            } else {
                No* temp = menor_valor_no(raiz->direita);
                raiz->chave = temp->chave;
                raiz->direita = remover_avl(raiz->direita, temp->chave);
            }
        }
    }

        if (raiz == NULL)
        return raiz;

    raiz->altura = 1 + maior(altura(raiz->esquerda), altura(raiz->direita));

    int balanceamento = obter_balanceamento(raiz);

    if (balanceamento > 1) {
        if (obter_balanceamento(raiz->esquerda) >= 0) {
            return rotacao_direita(raiz);
        } else {
            raiz->esquerda = rotacao_esquerda(raiz->esquerda);
            return rotacao_direita(raiz);
        }
    }

    if (balanceamento < -1) {
        if (obter_balanceamento(raiz->direita) <= 0) {
            return rotacao_esquerda(raiz);
        } else {
            raiz->direita = rotacao_direita(raiz->direita);
            return rotacao_esquerda(raiz);
        }
    }

    return raiz;
}

void pre_ordem(No *root) {
    if (root != NULL) {
        printf("%d ", root->chave);
        pre_ordem(root->esquerda);
        pre_ordem(root->direita);
    }
}

void limpar_tela(void){
#ifdef _WIN32
 system("cls");
#else
 system("clear");
#endif
}
