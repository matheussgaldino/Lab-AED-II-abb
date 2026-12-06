#ifndef ABB_H
#define ABB_H

/*
 * ABB (Arvore Binaria de Busca) de documentos.
 * Cada palavra da Trie tem uma ABB propria, ordenada por doc_id.
 * Cada no guarda: qual documento (doc_id) e quantas vezes a palavra
 * apareceu naquele documento (frequencia).
 */
typedef struct NoABB {
    int doc_id;
    int frequencia;
    struct NoABB *esq;   // doc_ids menores
    struct NoABB *dir;   // doc_ids maiores
} NoABB;

// Insere o doc_id. Se ja existir, so aumenta a frequencia. Devolve a raiz.
NoABB* inserirDocumento(NoABB* raiz, int doc_id);

// Procura o doc_id. Devolve o no ou NULL se nao existir.
NoABB* buscarDocumento(NoABB* raiz, int doc_id);

// Imprime "doc_id: frequencia" em ordem crescente de doc_id.
void imprimirDocumentos(NoABB* raiz);

// Altura da arvore (arvore vazia = 0, um no so = 1).
int alturaABB(NoABB* raiz);

// Quantidade de nos (= quantidade de documentos diferentes).
int contarNos(NoABB* raiz);

// Libera a memoria de toda a arvore.
void liberarABB(NoABB* raiz);

#endif
