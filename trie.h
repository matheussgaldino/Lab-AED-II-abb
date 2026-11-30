#ifndef TRIE_H
#define TRIE_H

typedef struct NoTrie {
    struct NoTrie *filhos[26];
    int ehFimDePalavra;
    // Semana 2: adicionar aqui o ponteiro para a raiz da ABB
    // struct NoABB *docs;
} NoTrie;

NoTrie* criarNoTrie();
void inserirPalavra(NoTrie* raiz, const char* palavra);
NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo);
void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador);

#endif