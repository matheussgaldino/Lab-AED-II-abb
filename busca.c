#include <stdio.h>    // printf
#include <stdlib.h>   // funcoes gerais da biblioteca padrao
#include <string.h>   // strcmp (comparar strings)
#include <ctype.h>    // isspace e tolower
#include <time.h>     // clock, clock_t e CLOCKS_PER_SEC (medir tempo)
#include "busca.h"    // prototipos da busca (ja traz trie.h e abb.h)

#define MAX_PALAVRA_BUSCA 64      // tamanho maximo de uma palavra na busca linear
#define REPETICOES_BENCHMARK 1000 // repete 1000x porque uma consulta so e rapida demais para medir

// Percorre a ABB menor EM ORDEM e procura cada doc_id na ABB maior (recursiva).
static void percorrerIntersecao(NoABB* menor, NoABB* maior, int* encontrados) {
    if (menor == NULL) return;                             // caso base: subarvore vazia

    percorrerIntersecao(menor->esq, maior, encontrados);   // 1) visita a esquerda (docs menores)

    NoABB* noMaior = buscarDocumento(maior, menor->doc_id);  // 2) procura este doc na ABB maior
    if (noMaior != NULL) {                                 // achou: o doc tem as duas palavras
        printf("  doc %d: soma das frequencias = %d\n",    // imprime o doc e a soma das frequencias
               menor->doc_id, menor->frequencia + noMaior->frequencia);  // freq da palavra 1 + freq da palavra 2
        (*encontrados)++;                                  // conta mais um doc na intersecao (ponteiro: valor compartilhado)
    }                                                      // fim do if

    percorrerIntersecao(menor->dir, maior, encontrados);   // 3) visita a direita (docs maiores)
}                                                          // fim de percorrerIntersecao

// Busca AND: documentos que contem as duas palavras.
void buscarAND(NoABB* abb1, NoABB* abb2) {
    if (abb1 == NULL || abb2 == NULL) {                    // alguma palavra nao existe em nenhum doc
        printf("Nenhum documento contem ambos os termos.\n");  // entao nao ha intersecao
        return;                                            // sai da funcao
    }                                                      // fim do if

    int n1 = contarNos(abb1);                              // quantos docs tem a palavra 1
    int n2 = contarNos(abb2);                              // quantos docs tem a palavra 2

    NoABB* menor = (n1 <= n2) ? abb1 : abb2;               // escolhe a ABB com menos nos para percorrer
    NoABB* maior = (n1 <= n2) ? abb2 : abb1;               // a outra e onde vamos buscar (menos buscas no total)

    int encontrados = 0;                                   // contador de docs na intersecao
    percorrerIntersecao(menor, maior, &encontrados);       // faz a intersecao (passa o endereco do contador)

    if (encontrados == 0) {                                // nenhum doc em comum
        printf("Nenhum documento contem ambos os termos.\n");  // avisa
    } else {                                               // achou pelo menos um
        printf("Total: %d documento(s) na intersecao.\n", encontrados);  // mostra o total
    }                                                      // fim do if/else
}                                                          // fim de buscarAND

/* Versao silenciosa para medir apenas CPU sem custo de printf no loop */
static int contarIntersecaoIndexada(NoTrie* raiz, const char* p1, const char* p2) {
    NoTrie* no1 = buscarPrefixo(raiz, p1);                 // acha o no da palavra 1 na Trie
    NoTrie* no2 = buscarPrefixo(raiz, p2);                 // acha o no da palavra 2 na Trie

    if (no1 == NULL || !no1->ehFimDePalavra || no2 == NULL || !no2->ehFimDePalavra) {  // alguma nao e palavra completa?
        return 0;                                          // entao nao ha docs em comum
    }                                                      // fim do if

    NoABB* abb1 = no1->docs;                               // ABB de documentos da palavra 1
    NoABB* abb2 = no2->docs;                               // ABB de documentos da palavra 2
    if (abb1 == NULL || abb2 == NULL) return 0;            // seguranca: alguma ABB vazia

    NoABB* menor = (contarNos(abb1) <= contarNos(abb2)) ? abb1 : abb2;  // ABB com menos nos
    NoABB* maior = (menor == abb1) ? abb2 : abb1;          // a outra ABB

    // Pilha manual para percorrer a menor ABB sem sobrecarga de I/O
    NoABB* pilha[256];                                     // vetor usado como pilha de nos
    int topo = -1;                                         // -1 = pilha vazia
    NoABB* atual = menor;                                  // comeca pela raiz da ABB menor
    int encontrados = 0;                                   // contador da intersecao

    while (atual != NULL || topo >= 0) {                   // enquanto houver no para visitar ou algo na pilha
        while (atual != NULL) {                            // desce o maximo possivel para a esquerda
            pilha[++topo] = atual;                         // empilha o no atual (sobe o topo e guarda)
            atual = atual->esq;                            // vai para o filho da esquerda
        }                                                  // fim do while interno
        atual = pilha[topo--];                             // desempilha: e o menor doc ainda nao visitado
        if (buscarDocumento(maior, atual->doc_id) != NULL) {  // esse doc tambem esta na ABB maior?
            encontrados++;                                 // sim: conta na intersecao
        }                                                  // fim do if
        atual = atual->dir;                                // agora vai para a subarvore da direita
    }                                                      // fim do while (mesmo resultado do percurso em ordem recursivo)

    return encontrados;                                    // devolve quantos docs tem as duas palavras
}                                                          // fim de contarIntersecaoIndexada

/* Varredura linear bruta nos textos carregados em memoria (sem Trie e sem ABB) */
static int executarBuscaLinearUnica(char** textosBrutos, int numDocs,
                                    const char* p1, const char* p2, int imprimir) {  // imprimir = 1 mostra, 0 so conta
    int encontrados = 0;                                   // docs que tem as duas palavras

    for (int d = 1; d <= numDocs; d++) {                   // para cada documento (1 ate numDocs)
        const char* texto = textosBrutos[d];               // pega o texto inteiro desse documento
        if (texto == NULL) continue;                       // arquivo nao foi carregado: pula

        int freq1 = 0;                                     // vezes que a palavra 1 aparece neste doc
        int freq2 = 0;                                     // vezes que a palavra 2 aparece neste doc
        char palavra[MAX_PALAVRA_BUSCA];                   // buffer da palavra sendo montada
        int tam = 0;                                       // tamanho atual da palavra montada

        for (size_t i = 0; texto[i] != '\0'; i++) {        // percorre o texto caractere por caractere
            unsigned char uc = (unsigned char) texto[i];   // converte para unsigned (isspace/tolower exigem)
            if (isspace(uc)) {                             // e espaco, quebra de linha ou tab? fim de palavra
                if (tam > 0) {                             // so se tinha alguma palavra montada
                    palavra[tam] = '\0';                   // fecha a string
                    if (strcmp(palavra, p1) == 0) freq1++; // igual a palavra 1? conta
                    if (strcmp(palavra, p2) == 0) freq2++; // igual a palavra 2? conta
                    tam = 0;                               // zera para comecar a proxima palavra
                }                                          // fim do if
            } else {                                       // nao e espaco: faz parte da palavra
                char l = (char) tolower(uc);               // passa para minuscula
                if (l >= 'a' && l <= 'z' && tam < MAX_PALAVRA_BUSCA - 1) {  // so letras a-z e se couber
                    palavra[tam++] = l;                    // guarda a letra e avanca o tamanho
                }                                          // fim do if (pontuacao e acentos sao ignorados)
            }                                              // fim do if/else
        }                                                  // fim do for do texto

        if (tam > 0) {                                     // sobrou uma ultima palavra sem espaco depois?
            palavra[tam] = '\0';                           // fecha a string
            if (strcmp(palavra, p1) == 0) freq1++;         // compara com a palavra 1
            if (strcmp(palavra, p2) == 0) freq2++;         // compara com a palavra 2
        }                                                  // fim do if

        if (freq1 > 0 && freq2 > 0) {                      // as duas palavras aparecem neste doc?
            encontrados++;                                 // conta o doc
            if (imprimir) {                                // se pediu para imprimir
                printf("  doc %d: soma das frequencias = %d\n", d, freq1 + freq2);  // mostra o doc
            }                                              // fim do if
        }                                                  // fim do if
    }                                                      // fim do for dos documentos

    return encontrados;                                    // devolve quantos docs tem as duas palavras
}                                                          // fim de executarBuscaLinearUnica

// Mede o tempo das duas formas de busca e compara.
void benchmarkBuscaLinear(NoTrie* raiz, char** textosBrutos, int numDocs,
                          const char* palavra1, const char* palavra2) {
    printf("=== Benchmark AND: \"%s\" && \"%s\" ===\n", palavra1, palavra2);  // titulo (\" imprime aspas)

    // 1. Medicao Indexada (Trie + ABB)
    clock_t inicioIdx = clock();                           // marca o tempo de CPU no inicio
    int resIdx = 0;                                        // resultado da busca indexada
    for (int i = 0; i < REPETICOES_BENCHMARK; i++) {       // repete 1000 vezes
        resIdx = contarIntersecaoIndexada(raiz, palavra1, palavra2);  // busca usando o indice
    }                                                      // fim do for
    clock_t fimIdx = clock();                              // marca o tempo no fim
    double tempoTotalIdx = (double) (fimIdx - inicioIdx) / CLOCKS_PER_SEC;  // converte para segundos

    // 2. Medicao Varredura Linear em Memoria
    clock_t inicioLin = clock();                           // marca o inicio
    int resLin = 0;                                        // resultado da busca linear
    for (int i = 0; i < REPETICOES_BENCHMARK; i++) {       // repete 1000 vezes
        resLin = executarBuscaLinearUnica(textosBrutos, numDocs, palavra1, palavra2, 0);  // busca lendo os textos (sem imprimir)
    }                                                      // fim do for
    clock_t fimLin = clock();                              // marca o fim
    double tempoTotalLin = (double) (fimLin - inicioLin) / CLOCKS_PER_SEC;  // converte para segundos

    printf("Documentos encontrados: %d (Indice) | %d (Linear)\n", resIdx, resLin);  // os dois tem que dar igual
    printf("Tempo para %d consultas:\n", REPETICOES_BENCHMARK);                      // cabecalho dos tempos
    printf("  Trie + ABB      : %.6f s (media: %.6f ms/consulta)\n",                // tempo total e media do indice
           tempoTotalIdx, (tempoTotalIdx / REPETICOES_BENCHMARK) * 1000.0);         // media = total / 1000, em ms
    printf("  Varredura Linear: %.6f s (media: %.6f ms/consulta)\n",                // tempo total e media da linear
           tempoTotalLin, (tempoTotalLin / REPETICOES_BENCHMARK) * 1000.0);         // media em ms

    if (tempoTotalIdx > 0.0) {                             // evita divisao por zero
        printf("Speedup (Linear / Indexada): %.2fx mais rapida\n",  // quantas vezes o indice foi mais rapido
               tempoTotalLin / tempoTotalIdx);             // tempo linear dividido pelo tempo indexado
    }                                                      // fim do if
}                                                          // fim de benchmarkBuscaLinear
