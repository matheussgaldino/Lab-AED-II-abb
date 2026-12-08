#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"
#include "busca.h"

#define NUM_DOCS_PADRAO 100
#define MAX_PALAVRA 64
#define MAX_CAMINHO 256
#define MAX_LINHA 256

/* Carrega o conteudo bruto do arquivo para um buffer em memoria (usado no benchmark). */
char* carregarTextoBruto(const char* caminho) {
    FILE* f = fopen(caminho, "rb");
    if (f == NULL) return NULL;

    fseek(f, 0, SEEK_END);
    long tamanho = ftell(f);
    if (tamanho < 0) {
        fclose(f);
        return NULL;
    }
    rewind(f);

    char* buffer = (char*) malloc((size_t) tamanho + 1);
    if (buffer == NULL) {
        fclose(f);
        return NULL;
    }

    size_t lidos = fread(buffer, 1, (size_t) tamanho, f);
    buffer[lidos] = '\0';
    fclose(f);
    return buffer;
}

int processarArquivo(const char* caminho, NoTrie* raiz, int doc_id) {
    FILE* f = fopen(caminho, "r");
    if (f == NULL) return -1;

    char palavra[MAX_PALAVRA];
    int tam = 0;
    int total = 0;
    int c;

    while ((c = fgetc(f)) != EOF) {
        unsigned char uc = (unsigned char) c;

        if (isspace(uc)) {
            if (tam > 0) {
                palavra[tam] = '\0';
                inserirPalavra(raiz, palavra, doc_id);
                total++;
                tam = 0;
            }
        } else {
            char l = (char) tolower(uc);
            if (l >= 'a' && l <= 'z' && tam < MAX_PALAVRA - 1) {
                palavra[tam++] = l;
            }
        }
    }

    if (tam > 0) {
        palavra[tam] = '\0';
        inserirPalavra(raiz, palavra, doc_id);
        total++;
    }

    fclose(f);
    return total;
}

void normalizar(char* s) {
    int j = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        char l = (char) tolower((unsigned char) s[i]);
        if (l >= 'a' && l <= 'z') s[j++] = l;
    }
    s[j] = '\0';
}

NoTrie* buscarPalavra(NoTrie* raiz, const char* palavra) {
    NoTrie* no = buscarPrefixo(raiz, palavra);
    if (no != NULL && no->ehFimDePalavra) return no;
    return NULL;
}

int main(int argc, char* argv[]) {
    int numDocs = NUM_DOCS_PADRAO;
    if (argc > 1) numDocs = atoi(argv[1]);

    NoTrie* raiz = criarNoTrie();
    char** textosBrutos = (char**) calloc((size_t) (numDocs + 1), sizeof(char*));
    if (textosBrutos == NULL) {
        fprintf(stderr, "Erro: falha de alocacao de memoria.\n");
        return EXIT_FAILURE;
    }

    int lidos = 0;
    long totalPalavras = 0;
    for (int i = 1; i <= numDocs; i++) {
        char caminho[MAX_CAMINHO];
        snprintf(caminho, sizeof(caminho), "livros/livro_%03d.txt", i);

        int n = processarArquivo(caminho, raiz, i);
        if (n < 0) {
            fprintf(stderr, "Aviso: nao foi possivel abrir %s\n", caminho);
        } else {
            lidos++;
            totalPalavras += n;
            textosBrutos[i] = carregarTextoBruto(caminho);
        }
    }

    printf("Arquivos lidos: %d/%d | Ocorrencias: %ld | Palavras unicas na Trie: %d\n\n",
           lidos, numDocs, totalPalavras, contarPalavrasUnicas(raiz));

    char linha[MAX_LINHA];
    char comando[MAX_PALAVRA];
    char arg1[MAX_PALAVRA];
    char arg2[MAX_PALAVRA];

    printf("Comandos:\n");
    printf("  prefixo <texto>\n");
    printf("  buscar <palavra>\n");
    printf("  raiox <palavra>\n");
    printf("  and <palavra1> <palavra2>\n");
    printf("  benchmark <palavra1> <palavra2>\n");
    printf("  sair\n> ");

    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        comando[0] = '\0';
        arg1[0] = '\0';
        arg2[0] = '\0';
        sscanf(linha, "%63s %63s %63s", comando, arg1, arg2);

        if (strcmp(comando, "sair") == 0) break;

        normalizar(arg1);
        normalizar(arg2);

        if (comando[0] == '\0') {
            // linha em branco
        } else if (strcmp(comando, "prefixo") == 0) {
            if (arg1[0] == '\0') {
                printf("Uso: prefixo <texto>\n");
            } else {
                NoTrie* no = buscarPrefixo(raiz, arg1);
                if (no == NULL) {
                    printf("Nenhuma palavra com o prefixo \"%s\".\n", arg1);
                } else {
                    char buffer[MAX_PALAVRA];
                    strcpy(buffer, arg1);
                    int contador = 0;
                    printf("Sugestoes para \"%s\":\n", arg1);
                    sugerirAutocomplete(no, buffer, (int) strlen(arg1), &contador);
                }
            }

        } else if (strcmp(comando, "buscar") == 0) {
            if (arg1[0] == '\0') {
                printf("Uso: buscar <palavra>\n");
            } else {
                NoTrie* no = buscarPalavra(raiz, arg1);
                if (no == NULL) {
                    printf("A palavra \"%s\" nao aparece em nenhum documento.\n", arg1);
                } else {
                    printf("\"%s\" aparece em %d documento(s):\n", arg1, contarNos(no->docs));
                    imprimirDocumentos(no->docs);
                }
            }

        } else if (strcmp(comando, "raiox") == 0) {
            if (arg1[0] == '\0') {
                printf("Uso: raiox <palavra>\n");
            } else {
                NoTrie* no = buscarPalavra(raiz, arg1);
                if (no == NULL) {
                    printf("A palavra \"%s\" nao aparece em nenhum documento.\n", arg1);
                } else {
                    printf("Raio-X de \"%s\": N = %d documento(s) | altura da ABB = %d\n",
                           arg1, contarNos(no->docs), alturaABB(no->docs));
                }
            }

        } else if (strcmp(comando, "and") == 0) {
            if (arg1[0] == '\0' || arg2[0] == '\0') {
                printf("Uso: and <palavra1> <palavra2>\n");
            } else {
                NoTrie* no1 = buscarPalavra(raiz, arg1);
                NoTrie* no2 = buscarPalavra(raiz, arg2);
                NoABB* abb1 = (no1 != NULL) ? no1->docs : NULL;
                NoABB* abb2 = (no2 != NULL) ? no2->docs : NULL;
                printf("Intersecao de \"%s\" e \"%s\":\n", arg1, arg2);
                buscarAND(abb1, abb2);
            }

        } else if (strcmp(comando, "benchmark") == 0) {
            if (arg1[0] == '\0' || arg2[0] == '\0') {
                printf("Uso: benchmark <palavra1> <palavra2>\n");
            } else {
                benchmarkBuscaLinear(raiz, textosBrutos, numDocs, arg1, arg2);
            }

        } else {
            printf("Comando invalido. Use: prefixo, buscar, raiox, and, benchmark ou sair.\n");
        }
        printf("\n> ");
    }

    for (int i = 1; i <= numDocs; i++) {
        free(textosBrutos[i]);
    }
    free(textosBrutos);
    liberarTrie(raiz);
    return 0;
}