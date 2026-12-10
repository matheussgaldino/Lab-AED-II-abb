#include <stdio.h>    // printf e fprintf
#include <stdlib.h>   // malloc, free e exit
#include "trie.h"     // struct NoTrie, constantes e prototipos (ja inclui o abb.h)

// Cria um no da Trie vazio (sem filhos, sem palavra, sem documentos).
NoTrie* criarNoTrie(void) {
    NoTrie* no = (NoTrie*) malloc(sizeof(NoTrie));         // reserva memoria para um no
    if (no == NULL) {                                      // malloc falhou (sem memoria)
        fprintf(stderr, "Erro: falha de alocacao de memoria.\n");  // avisa o erro
        exit(EXIT_FAILURE);                                // encerra o programa
    }                                                      // fim do if
    for (int i = 0; i < TAM_ALFABETO; i++) {               // para cada uma das 26 letras
        no->filhos[i] = NULL;                              // comeca sem nenhum filho
    }                                                      // fim do for
    no->ehFimDePalavra = 0;                                // ainda nao e fim de nenhuma palavra
    no->docs = NULL;   // Semana 2: ainda nenhum documento
    return no;                                             // devolve o no criado
}                                                          // fim de criarNoTrie

/*
 * Semana 2: agora recebe o doc_id do arquivo que esta sendo lido.
 * No ultimo caractere, registra o documento na ABB da palavra
 * (se o doc ja estava la, a ABB so aumenta a frequencia).
 */
void inserirPalavra(NoTrie* raiz, const char* palavra, int doc_id) {
    if (raiz == NULL || palavra == NULL || palavra[0] == '\0') return;  // nada a inserir (palavra vazia)

    NoTrie* atual = raiz;                                  // comeca a descer pela raiz
    for (int i = 0; palavra[i] != '\0'; i++) {             // percorre letra por letra ate o '\0'
        int idx = palavra[i] - 'a';                        // converte a letra em indice: 'a'->0, 'b'->1 ... 'z'->25
        if (idx < 0 || idx >= TAM_ALFABETO) return;        // seguranca: so aceita a-z
        if (atual->filhos[idx] == NULL) {                  // nao existe caminho para essa letra?
            atual->filhos[idx] = criarNoTrie();            // entao cria o no dessa letra
        }                                                  // fim do if
        atual = atual->filhos[idx];                        // desce para o no da letra
    }                                                      // fim do for: atual = no da ultima letra
    atual->ehFimDePalavra = 1;                             // marca que uma palavra termina aqui
    atual->docs = inserirDocumento(atual->docs, doc_id);   // LIGACAO TRIE -> ABB: registra o documento na ABB da palavra
}                                                          // fim de inserirPalavra

// Desce pela Trie seguindo o prefixo, SEM criar nos. Devolve o no final ou NULL.
NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo) {
    if (raiz == NULL || prefixo == NULL) return NULL;      // entrada invalida

    NoTrie* atual = raiz;                                  // comeca pela raiz
    for (int i = 0; prefixo[i] != '\0'; i++) {             // percorre cada letra do prefixo
        int idx = prefixo[i] - 'a';                        // letra -> indice (0 a 25)
        if (idx < 0 || idx >= TAM_ALFABETO) return NULL;   // caractere fora de a-z: nao existe
        if (atual->filhos[idx] == NULL) return NULL;       // caminho nao existe: nenhuma palavra comeca assim
        atual = atual->filhos[idx];                        // desce para o proximo no
    }                                                      // fim do for
    return atual;                                          // no da ultima letra do prefixo (pode nao ser fim de palavra)
}                                                          // fim de buscarPrefixo

/*
 * DFS a partir do no do prefixo.
 * 'buffer' deve conter o prefixo ja copiado nas posicoes [0, nivel-1];
 * 'nivel' e o tamanho atual da palavra montada.
 * 'contador' conta quantas palavras ja foram impressas (limite: MAX_SUGESTOES).
 */
void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador) {
    if (noPrefixo == NULL || *contador >= MAX_SUGESTOES) return;  // no vazio ou ja mostrou 10: para

    if (noPrefixo->ehFimDePalavra) {                       // este no fecha uma palavra?
        buffer[nivel] = '\0';                              // termina a string no tamanho atual
        printf("  %s\n", buffer);                          // imprime a palavra montada
        (*contador)++;                                     // conta mais uma sugestao (contador e ponteiro: compartilhado)
        if (*contador >= MAX_SUGESTOES) return;            // chegou em 10: para
    }                                                      // fim do if

    for (int i = 0; i < TAM_ALFABETO; i++) {               // tenta cada letra de 'a' ate 'z' (ordem alfabetica)
        if (noPrefixo->filhos[i] != NULL) {                // existe filho para essa letra?
            buffer[nivel] = (char) ('a' + i);              // escreve a letra na posicao atual do buffer
            sugerirAutocomplete(noPrefixo->filhos[i], buffer, nivel + 1, contador);  // desce um nivel (recursao)
            if (*contador >= MAX_SUGESTOES) return;        // se ja chegou em 10 la embaixo, para
        }                                                  // fim do if
    }                                                      // fim do for
}                                                          // fim de sugerirAutocomplete

// Libera a Trie inteira (pos-ordem: filhos, depois a ABB, depois o no).
void liberarTrie(NoTrie* raiz) {
    if (raiz == NULL) return;                              // nada a liberar
    for (int i = 0; i < TAM_ALFABETO; i++) {               // para cada um dos 26 filhos
        liberarTrie(raiz->filhos[i]);                      // libera a subarvore daquele filho
    }                                                      // fim do for
    liberarABB(raiz->docs);   // Semana 2: libera a ABB da palavra antes do no
    free(raiz);                                            // libera o proprio no
}                                                          // fim de liberarTrie

// Conta quantas palavras diferentes existem (nos com ehFimDePalavra = 1).
int contarPalavrasUnicas(NoTrie* raiz) {
    if (raiz == NULL) return 0;                            // sem no, sem palavra
    int total = raiz->ehFimDePalavra ? 1 : 0;              // conta 1 se este no fecha uma palavra (ternario)
    for (int i = 0; i < TAM_ALFABETO; i++) {               // para cada filho
        total += contarPalavrasUnicas(raiz->filhos[i]);    // soma as palavras daquela subarvore
    }                                                      // fim do for
    return total;                                          // devolve o total
}                                                          // fim de contarPalavrasUnicas
