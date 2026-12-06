#include <stdio.h>
#include <stdlib.h>
#include "abb.h"

// Cria um no novo com frequencia 1 (a primeira vez que a palavra aparece).
static NoABB* criarNoABB(int doc_id) {
    NoABB* novo = (NoABB*) malloc(sizeof(NoABB));
    if (novo == NULL) {
        fprintf(stderr, "Erro: falha de alocacao de memoria.\n");
        exit(EXIT_FAILURE);
    }
    novo->doc_id = doc_id;
    novo->frequencia = 1;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

NoABB* inserirDocumento(NoABB* raiz, int doc_id) {
    // Chegou num lugar vazio: cria o no aqui.
    if (raiz == NULL) {
        return criarNoABB(doc_id);
    }

    if (doc_id < raiz->doc_id) {
        raiz->esq = inserirDocumento(raiz->esq, doc_id);   // menores vao para a esquerda
    } else if (doc_id > raiz->doc_id) {
        raiz->dir = inserirDocumento(raiz->dir, doc_id);   // maiores vao para a direita
    } else {
        raiz->frequencia++;                                // documento repetido: so conta
    }
    return raiz;
}

NoABB* buscarDocumento(NoABB* raiz, int doc_id) {
    if (raiz == NULL) return NULL;                         // nao encontrou
    if (doc_id == raiz->doc_id) return raiz;               // encontrou
    if (doc_id < raiz->doc_id) return buscarDocumento(raiz->esq, doc_id);
    return buscarDocumento(raiz->dir, doc_id);
}

void imprimirDocumentos(NoABB* raiz) {
    if (raiz == NULL) return;
    imprimirDocumentos(raiz->esq);                         // 1) esquerda (menores)
    printf("  doc %d: %d vez(es)\n", raiz->doc_id, raiz->frequencia);  // 2) o proprio no
    imprimirDocumentos(raiz->dir);                         // 3) direita (maiores)
}

int alturaABB(NoABB* raiz) {
    if (raiz == NULL) return 0;
    int he = alturaABB(raiz->esq);
    int hd = alturaABB(raiz->dir);
    return 1 + (he > hd ? he : hd);                        // 1 + o lado mais alto
}

int contarNos(NoABB* raiz) {
    if (raiz == NULL) return 0;
    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}

void liberarABB(NoABB* raiz) {
    if (raiz == NULL) return;
    liberarABB(raiz->esq);
    liberarABB(raiz->dir);
    free(raiz);
}
