#ifndef TRIE_H
#define TRIE_H

#include "abb.h"

#define TAM_ALFABETO 26
#define MAX_SUGESTOES 10

typedef struct NoTrie {
    struct NoTrie *filhos[TAM_ALFABETO];
    int ehFimDePalavra;
    NoABB *docs;   // Semana 2: ABB com os documentos onde a palavra aparece
} NoTrie;

NoTrie* criarNoTrie(void);
void inserirPalavra(NoTrie* raiz, const char* palavra, int doc_id);
NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo);
void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador);
void liberarTrie(NoTrie* raiz);

int contarPalavrasUnicas(NoTrie* raiz);

#endif
