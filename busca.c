#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "busca.h"

#define MAX_PALAVRA_BUSCA 64
#define REPETICOES_BENCHMARK 1000

static void percorrerIntersecao(NoABB* menor, NoABB* maior, int* encontrados) {
    if (menor == NULL) return;

    percorrerIntersecao(menor->esq, maior, encontrados);

    NoABB* noMaior = buscarDocumento(maior, menor->doc_id);
    if (noMaior != NULL) {
        printf("  doc %d: soma das frequencias = %d\n",
               menor->doc_id, menor->frequencia + noMaior->frequencia);
        (*encontrados)++;
    }

    percorrerIntersecao(menor->dir, maior, encontrados);
}

void buscarAND(NoABB* abb1, NoABB* abb2) {
    if (abb1 == NULL || abb2 == NULL) {
        printf("Nenhum documento contem ambos os termos.\n");
        return;
    }

    int n1 = contarNos(abb1);
    int n2 = contarNos(abb2);

    NoABB* menor = (n1 <= n2) ? abb1 : abb2;
    NoABB* maior = (n1 <= n2) ? abb2 : abb1;

    int encontrados = 0;
    percorrerIntersecao(menor, maior, &encontrados);

    if (encontrados == 0) {
        printf("Nenhum documento contem ambos os termos.\n");
    } else {
        printf("Total: %d documento(s) na intersecao.\n", encontrados);
    }
}

/* Versao silenciosa para medir apenas CPU sem custo de printf no loop */
static int contarIntersecaoIndexada(NoTrie* raiz, const char* p1, const char* p2) {
    NoTrie* no1 = buscarPrefixo(raiz, p1);
    NoTrie* no2 = buscarPrefixo(raiz, p2);

    if (no1 == NULL || !no1->ehFimDePalavra || no2 == NULL || !no2->ehFimDePalavra) {
        return 0;
    }

    NoABB* abb1 = no1->docs;
    NoABB* abb2 = no2->docs;
    if (abb1 == NULL || abb2 == NULL) return 0;

    NoABB* menor = (contarNos(abb1) <= contarNos(abb2)) ? abb1 : abb2;
    NoABB* maior = (menor == abb1) ? abb2 : abb1;

    // Pilha manual para percorrer a menor ABB sem sobrecarga de I/O
    NoABB* pilha[256];
    int topo = -1;
    NoABB* atual = menor;
    int encontrados = 0;

    while (atual != NULL || topo >= 0) {
        while (atual != NULL) {
            pilha[++topo] = atual;
            atual = atual->esq;
        }
        atual = pilha[topo--];
        if (buscarDocumento(maior, atual->doc_id) != NULL) {
            encontrados++;
        }
        atual = atual->dir;
    }

    return encontrados;
}

/* Varredura linear bruta nos textos carregados em memoria (sem Trie e sem ABB) */
static int executarBuscaLinearUnica(char** textosBrutos, int numDocs,
                                    const char* p1, const char* p2, int imprimir) {
    int encontrados = 0;

    for (int d = 1; d <= numDocs; d++) {
        const char* texto = textosBrutos[d];
        if (texto == NULL) continue;

        int freq1 = 0;
        int freq2 = 0;
        char palavra[MAX_PALAVRA_BUSCA];
        int tam = 0;

        for (size_t i = 0; texto[i] != '\0'; i++) {
            unsigned char uc = (unsigned char) texto[i];
            if (isspace(uc)) {
                if (tam > 0) {
                    palavra[tam] = '\0';
                    if (strcmp(palavra, p1) == 0) freq1++;
                    if (strcmp(palavra, p2) == 0) freq2++;
                    tam = 0;
                }
            } else {
                char l = (char) tolower(uc);
                if (l >= 'a' && l <= 'z' && tam < MAX_PALAVRA_BUSCA - 1) {
                    palavra[tam++] = l;
                }
            }
        }

        if (tam > 0) {
            palavra[tam] = '\0';
            if (strcmp(palavra, p1) == 0) freq1++;
            if (strcmp(palavra, p2) == 0) freq2++;
        }

        if (freq1 > 0 && freq2 > 0) {
            encontrados++;
            if (imprimir) {
                printf("  doc %d: soma das frequencias = %d\n", d, freq1 + freq2);
            }
        }
    }

    return encontrados;
}

void benchmarkBuscaLinear(NoTrie* raiz, char** textosBrutos, int numDocs,
                          const char* palavra1, const char* palavra2) {
    printf("=== Benchmark AND: \"%s\" && \"%s\" ===\n", palavra1, palavra2);

    // 1. Medicao Indexada (Trie + ABB)
    clock_t inicioIdx = clock();
    int resIdx = 0;
    for (int i = 0; i < REPETICOES_BENCHMARK; i++) {
        resIdx = contarIntersecaoIndexada(raiz, palavra1, palavra2);
    }
    clock_t fimIdx = clock();
    double tempoTotalIdx = (double) (fimIdx - inicioIdx) / CLOCKS_PER_SEC;

    // 2. Medicao Varredura Linear em Memoria
    clock_t inicioLin = clock();
    int resLin = 0;
    for (int i = 0; i < REPETICOES_BENCHMARK; i++) {
        resLin = executarBuscaLinearUnica(textosBrutos, numDocs, palavra1, palavra2, 0);
    }
    clock_t fimLin = clock();
    double tempoTotalLin = (double) (fimLin - inicioLin) / CLOCKS_PER_SEC;

    printf("Documentos encontrados: %d (Indice) | %d (Linear)\n", resIdx, resLin);
    printf("Tempo para %d consultas:\n", REPETICOES_BENCHMARK);
    printf("  Trie + ABB      : %.6f s (media: %.6f ms/consulta)\n",
           tempoTotalIdx, (tempoTotalIdx / REPETICOES_BENCHMARK) * 1000.0);
    printf("  Varredura Linear: %.6f s (media: %.6f ms/consulta)\n",
           tempoTotalLin, (tempoTotalLin / REPETICOES_BENCHMARK) * 1000.0);

    if (tempoTotalIdx > 0.0) {
        printf("Speedup (Linear / Indexada): %.2fx mais rapida\n",
               tempoTotalLin / tempoTotalIdx);
    }
}