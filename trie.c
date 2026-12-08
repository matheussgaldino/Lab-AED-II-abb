#include <stdio.h>
#include <stdlib.h>
#include "trie.h"

NoTrie* criarNoTrie(void) {
    NoTrie* no = (NoTrie*) malloc(sizeof(NoTrie));
    if (no == NULL) {
        fprintf(stderr, "Erro: falha de alocacao de memoria.\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < TAM_ALFABETO; i++) {
        no->filhos[i] = NULL;
    }
    no->ehFimDePalavra = 0;
    no->docs = NULL;   // Semana 2: ainda nenhum documento
    return no;
}

/*
 * Semana 2: agora recebe o doc_id do arquivo que esta sendo lido.
 * No ultimo caractere, registra o documento na ABB da palavra
 * (se o doc ja estava la, a ABB so aumenta a frequencia).
 */
void inserirPalavra(NoTrie* raiz, const char* palavra, int doc_id) {
    if (raiz == NULL || palavra == NULL || palavra[0] == '\0') return;

    NoTrie* atual = raiz;
    for (int i = 0; palavra[i] != '\0'; i++) {
        int idx = palavra[i] - 'a';
        if (idx < 0 || idx >= TAM_ALFABETO) return; // seguranca: so aceita a-z
        if (atual->filhos[idx] == NULL) {
            atual->filhos[idx] = criarNoTrie();
        }
        atual = atual->filhos[idx];
    }
    atual->ehFimDePalavra = 1;
    atual->docs = inserirDocumento(atual->docs, doc_id);
}

NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo) {
    if (raiz == NULL || prefixo == NULL) return NULL;

    NoTrie* atual = raiz;
    for (int i = 0; prefixo[i] != '\0'; i++) {
        int idx = prefixo[i] - 'a';
        if (idx < 0 || idx >= TAM_ALFABETO) return NULL;
        if (atual->filhos[idx] == NULL) return NULL;
        atual = atual->filhos[idx];
    }
    return atual;
}

/*
 * DFS a partir do no do prefixo.
 * 'buffer' deve conter o prefixo ja copiado nas posicoes [0, nivel-1];
 * 'nivel' e o tamanho atual da palavra montada.
 * 'contador' conta quantas palavras ja foram impressas (limite: MAX_SUGESTOES).
 */
void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador) {
    if (noPrefixo == NULL || *contador >= MAX_SUGESTOES) return;

    if (noPrefixo->ehFimDePalavra) {
        buffer[nivel] = '\0';
        printf("  %s\n", buffer);
        (*contador)++;
        if (*contador >= MAX_SUGESTOES) return;
    }

    for (int i = 0; i < TAM_ALFABETO; i++) {
        if (noPrefixo->filhos[i] != NULL) {
            buffer[nivel] = (char) ('a' + i);
            sugerirAutocomplete(noPrefixo->filhos[i], buffer, nivel + 1, contador);
            if (*contador >= MAX_SUGESTOES) return;
        }
    }
}

void liberarTrie(NoTrie* raiz) {
    if (raiz == NULL) return;
    for (int i = 0; i < TAM_ALFABETO; i++) {
        liberarTrie(raiz->filhos[i]);
    }
    liberarABB(raiz->docs);   // Semana 2: libera a ABB da palavra antes do no
    free(raiz);
}

int contarPalavrasUnicas(NoTrie* raiz) {
    if (raiz == NULL) return 0;
    int total = raiz->ehFimDePalavra ? 1 : 0;
    for (int i = 0; i < TAM_ALFABETO; i++) {
        total += contarPalavrasUnicas(raiz->filhos[i]);
    }
    return total;
}
