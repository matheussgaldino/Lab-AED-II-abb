#ifndef BUSCA_H
#define BUSCA_H

#include "trie.h"
#include "abb.h"

/*
 * Percorre a ABB com menor numero de nos e verifica na maior
 * se cada doc_id tambem existe, exibindo a intersecao e a soma das frequencias.
 */
void buscarAND(NoABB* abb1, NoABB* abb2);

/*
 * Compara o tempo de execucao da busca AND usando o indice (Trie + ABB)
 * contra a varredura linear nos textos brutos carregados em memoria.
 */
void benchmarkBuscaLinear(NoTrie* raiz, char** textosBrutos, int numDocs,
                          const char* palavra1, const char* palavra2);

#endif