#ifndef TRIE_H   // include guard: evita incluir este arquivo duas vezes
#define TRIE_H   // marca que o trie.h ja foi incluido

#include "abb.h"   // precisa do tipo NoABB, porque cada no da Trie aponta para uma ABB

#define TAM_ALFABETO 26    // 26 letras (a ate z) = 26 filhos por no
#define MAX_SUGESTOES 10   // maximo de palavras mostradas no autocompletar

typedef struct NoTrie {                    // no da Trie (arvore de prefixos)
    struct NoTrie *filhos[TAM_ALFABETO];   // filhos[0] = 'a', filhos[1] = 'b', ..., filhos[25] = 'z'
    int ehFimDePalavra;                    // 1 se alguma palavra termina neste no, 0 se e so prefixo
    NoABB *docs;   // Semana 2: ABB com os documentos onde a palavra aparece
} NoTrie;                                  // fecha a struct e da o apelido NoTrie

// Prototipos (o corpo esta no trie.c):
NoTrie* criarNoTrie(void);                                                 // cria um no vazio
void inserirPalavra(NoTrie* raiz, const char* palavra, int doc_id);        // insere palavra + documento
NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo);                  // acha o no do fim do prefixo
void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador);  // lista palavras a partir de um no
void liberarTrie(NoTrie* raiz);                                            // libera a Trie inteira (e as ABBs)

int contarPalavrasUnicas(NoTrie* raiz);   // conta quantas palavras diferentes existem na Trie

#endif   // fim do include guard
