#ifndef TRIE_H
#define TRIE_H

#define TAM_ALFABETO 26
#define MAX_SUGESTOES 10

typedef struct NoTrie {
    struct NoTrie *filhos[TAM_ALFABETO];
    int ehFimDePalavra;
    // Semana 2: adicionar aqui o ponteiro para a raiz da ABB
    // struct NoABB *docs;
} NoTrie;

NoTrie* criarNoTrie(void);
void inserirPalavra(NoTrie* raiz, const char* palavra);
NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo);
void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador);
void liberarTrie(NoTrie* raiz);

#endif
