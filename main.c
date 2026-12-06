#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"

#define NUM_DOCS_PADRAO 100
#define MAX_PALAVRA 64
#define MAX_CAMINHO 256

/* Notas implementação  semana 01:

 * Lê um arquivo txt e insere cada palavra normalizada na trie
 * Padrinização: tolower + descarta tudo que nao for letra A a z.
 * Espaços/quebras de linha separam as palavras
 * Retorna a quantidade de palavras lidas (ou -1 se nao abriu o arquivo).
 */
int processarArquivo(const char* caminho, NoTrie* raiz) {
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
                inserirPalavra(raiz, palavra);
                total++;
                tam = 0;
            }
        } else {
            char l = (char) tolower(uc);
            if (l >= 'a' && l <= 'z' && tam < MAX_PALAVRA - 1) {
                palavra[tam++] = l;
            }
            // qualquer outro caractere (pontuacao, numero, especial) e descartado
        }
    }

    if (tam > 0) { // ultima palavra sem espaco/quebra no fim do arquivo
        palavra[tam] = '\0';
        inserirPalavra(raiz, palavra);
        total++;
    }

    fclose(f);
    return total;
}

/* Normaliza o texto digitado pelo usuario (mesmas regras dos documentos). */
void normalizar(char* s) {
    int j = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        char l = (char) tolower((unsigned char) s[i]);
        if (l >= 'a' && l <= 'z') s[j++] = l;
    }
    s[j] = '\0';
}

int main(int argc, char* argv[]) {
    int numDocs = NUM_DOCS_PADRAO;
    if (argc > 1) numDocs = atoi(argv[1]);

    NoTrie* raiz = criarNoTrie();

    int lidos = 0;
    long totalPalavras = 0;
    for (int i = 1; i <= numDocs; i++) {
        char caminho[MAX_CAMINHO];
        snprintf(caminho, sizeof(caminho), "dataset/doc%d.txt", i);

        int n = processarArquivo(caminho, raiz);
        if (n < 0) {
            fprintf(stderr, "Aviso: nao foi possivel abrir %s\n", caminho);
        } else {
            lidos++;
            totalPalavras += n;
        }
    }
    printf("Arquivos lidos: %d/%d | Palavras processadas: %ld\n\n", lidos, numDocs, totalPalavras);

    char entrada[MAX_PALAVRA];
    printf("Digite um prefixo para autocomplete (ou 'sair'): ");
    while (fgets(entrada, sizeof(entrada), stdin) != NULL) {
        entrada[strcspn(entrada, "\n")] = '\0';
        if (strcmp(entrada, "sair") == 0) break;

        normalizar(entrada);
        if (entrada[0] == '\0') {
            printf("Prefixo vazio.\n");
        } else {
            NoTrie* no = buscarPrefixo(raiz, entrada);
            if (no == NULL) {
                printf("Nenhuma palavra com o prefixo \"%s\".\n", entrada);
            } else {
                char buffer[MAX_PALAVRA];
                strcpy(buffer, entrada);
                int contador = 0;
                printf("Sugestoes para \"%s\":\n", entrada);
                sugerirAutocomplete(no, buffer, (int) strlen(entrada), &contador);
            }
        }
        printf("\nDigite um prefixo para autocomplete (ou 'sair'): ");
    }

    liberarTrie(raiz);
    return 0;
}
