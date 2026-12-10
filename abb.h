#ifndef ABB_H   // include guard: se ABB_H ainda nao foi definido, entra aqui
#define ABB_H   // define ABB_H para que este arquivo nao seja incluido duas vezes

/*
 * ABB (Arvore Binaria de Busca) de documentos.
 * Cada palavra da Trie tem uma ABB propria, ordenada por doc_id.
 * Cada no guarda: qual documento (doc_id) e quantas vezes a palavra
 * apareceu naquele documento (frequencia).
 */
typedef struct NoABB {   // typedef: depois podemos escrever so "NoABB" em vez de "struct NoABB"
    int doc_id;          // numero do documento (livro 1, 2, ..., 100); e a chave da arvore
    int frequencia;      // quantas vezes a palavra apareceu nesse documento
    struct NoABB *esq;   // filho da esquerda: doc_ids menores
    struct NoABB *dir;   // filho da direita: doc_ids maiores
} NoABB;                 // fecha a struct e da o apelido NoABB

// Os prototipos abaixo so declaram as funcoes; o corpo delas esta no abb.c.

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

#endif   // fim do include guard (fecha o #ifndef da primeira linha)
