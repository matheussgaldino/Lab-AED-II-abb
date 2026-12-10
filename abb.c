#include <stdio.h>    // printf e fprintf
#include <stdlib.h>   // malloc, free, exit e EXIT_FAILURE
#include "abb.h"      // nossa struct NoABB e os prototipos (aspas = arquivo do projeto)

// Cria um no novo com frequencia 1 (a primeira vez que a palavra aparece).
// "static" = funcao auxiliar que so pode ser usada dentro deste arquivo.
static NoABB* criarNoABB(int doc_id) {
    NoABB* novo = (NoABB*) malloc(sizeof(NoABB));          // reserva memoria para um no
    if (novo == NULL) {                                    // malloc devolve NULL se faltar memoria
        fprintf(stderr, "Erro: falha de alocacao de memoria.\n");  // mostra o erro na saida de erro
        exit(EXIT_FAILURE);                                // encerra o programa com codigo de falha
    }                                                      // fim do if
    novo->doc_id = doc_id;                                 // guarda qual e o documento
    novo->frequencia = 1;                                  // primeira ocorrencia nesse documento
    novo->esq = NULL;                                      // ainda nao tem filho na esquerda
    novo->dir = NULL;                                      // ainda nao tem filho na direita
    return novo;                                           // devolve o endereco do no criado
}                                                          // fim de criarNoABB

// Insere um documento na ABB (recursiva). Sempre devolve a raiz da arvore.
NoABB* inserirDocumento(NoABB* raiz, int doc_id) {
    // Chegou num lugar vazio: cria o no aqui.
    if (raiz == NULL) {                                    // caso base da recursao
        return criarNoABB(doc_id);                         // o no novo vira a raiz desta subarvore
    }                                                      // fim do if

    if (doc_id < raiz->doc_id) {                           // doc menor que o do no atual?
        raiz->esq = inserirDocumento(raiz->esq, doc_id);   // menores vao para a esquerda (e o pai guarda o retorno)
    } else if (doc_id > raiz->doc_id) {                    // doc maior que o do no atual?
        raiz->dir = inserirDocumento(raiz->dir, doc_id);   // maiores vao para a direita (e o pai guarda o retorno)
    } else {                                               // nem menor nem maior: e igual
        raiz->frequencia++;                                // documento repetido: so conta mais uma vez
    }                                                      // fim do if/else
    return raiz;                                           // devolve a raiz (ela nao muda aqui)
}                                                          // fim de inserirDocumento

// Procura um doc_id na ABB (recursiva). Devolve o no ou NULL.
NoABB* buscarDocumento(NoABB* raiz, int doc_id) {
    if (raiz == NULL) return NULL;                         // nao encontrou (chegou no fim da arvore)
    if (doc_id == raiz->doc_id) return raiz;               // encontrou: devolve o no
    if (doc_id < raiz->doc_id) return buscarDocumento(raiz->esq, doc_id);  // menor: procura so na esquerda
    return buscarDocumento(raiz->dir, doc_id);             // maior: procura so na direita
}                                                          // fim de buscarDocumento

// Imprime os documentos em ordem crescente (percurso EM ORDEM).
void imprimirDocumentos(NoABB* raiz) {
    if (raiz == NULL) return;                              // arvore vazia: nada a imprimir
    imprimirDocumentos(raiz->esq);                         // 1) esquerda (menores)
    printf("  doc %d: %d vez(es)\n", raiz->doc_id, raiz->frequencia);  // 2) o proprio no
    imprimirDocumentos(raiz->dir);                         // 3) direita (maiores)
}                                                          // fim de imprimirDocumentos

// Calcula a altura da arvore (recursiva).
int alturaABB(NoABB* raiz) {
    if (raiz == NULL) return 0;                            // arvore vazia tem altura 0
    int he = alturaABB(raiz->esq);                         // altura da subarvore esquerda
    int hd = alturaABB(raiz->dir);                         // altura da subarvore direita
    return 1 + (he > hd ? he : hd);                        // 1 (este no) + o lado mais alto (ternario)
}                                                          // fim de alturaABB

// Conta quantos nos (documentos) a arvore tem (recursiva).
int contarNos(NoABB* raiz) {
    if (raiz == NULL) return 0;                            // arvore vazia tem 0 nos
    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);  // este no + nos da esquerda + nos da direita
}                                                          // fim de contarNos

// Libera toda a memoria da arvore (percurso POS-ORDEM: filhos antes do pai).
void liberarABB(NoABB* raiz) {
    if (raiz == NULL) return;                              // nada a liberar
    liberarABB(raiz->esq);                                 // libera toda a subarvore esquerda
    liberarABB(raiz->dir);                                 // libera toda a subarvore direita
    free(raiz);                                            // so agora libera o proprio no
}                                                          // fim de liberarABB
