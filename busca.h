#ifndef BUSCA_H   // include guard: evita incluir este arquivo duas vezes
#define BUSCA_H   // marca que o busca.h ja foi incluido

#include "trie.h"   // precisa do tipo NoTrie (usado no benchmark)
#include "abb.h"    // precisa do tipo NoABB (usado no AND); o guard impede duplicar

/*
 * Percorre a ABB com menor numero de nos e verifica na maior
 * se cada doc_id tambem existe, exibindo a intersecao e a soma das frequencias.
 */
void buscarAND(NoABB* abb1, NoABB* abb2);   // recebe as ABBs das duas palavras

/*
 * Compara o tempo de execucao da busca AND usando o indice (Trie + ABB)
 * contra a varredura linear nos textos brutos carregados em memoria.
 */
void benchmarkBuscaLinear(NoTrie* raiz, char** textosBrutos, int numDocs,   // raiz da Trie, textos e quantidade de docs
                          const char* palavra1, const char* palavra2);      // as duas palavras da consulta

#endif   // fim do include guard
