#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"

#define NUM_DOCS_PADRAO 100
#define MAX_PALAVRA 64
#define MAX_CAMINHO 256
#define MAX_LINHA 256

/* Notas implementação  semana 01:

 * Lê um arquivo txt e insere cada palavra normalizada na trie
 * Padrinização: tolower + descarta tudo que nao for letra A a z.
 * Espaços/quebras de linha separam as palavras
 * Retorna a quantidade de palavras lidas (ou -1 se nao abriu o arquivo).
 *
 * Semana 2: recebe o doc_id do arquivo e repassa para inserirPalavra.
 */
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
            // qualquer outro caractere (pontuacao, numero, especial) e descartado
        }
    }

    if (tam > 0) { // ultima palavra sem espaco/quebra no fim do arquivo
        palavra[tam] = '\0';
        inserirPalavra(raiz, palavra, doc_id);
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

/* Semana 2: devolve o no da palavra COMPLETA (nao so prefixo), ou NULL se ela nao existe. */
NoTrie* buscarPalavra(NoTrie* raiz, const char* palavra) {
    NoTrie* no = buscarPrefixo(raiz, palavra);
    if (no != NULL && no->ehFimDePalavra) return no;
    return NULL;
}

int main(int argc, char* argv[]) {
    int numDocs = NUM_DOCS_PADRAO;
    if (argc > 1) numDocs = atoi(argv[1]);

    NoTrie* raiz = criarNoTrie();

    int lidos = 0;
    long totalPalavras = 0;
    for (int i = 1; i <= numDocs; i++) {
        char caminho[MAX_CAMINHO];
        // Os arquivos do grupo estao em livros/livro_001.txt ... livro_100.txt
        snprintf(caminho, sizeof(caminho), "livros/livro_%03d.txt", i);

        int n = processarArquivo(caminho, raiz, i);   // o doc_id e o numero do arquivo
        if (n < 0) {
            fprintf(stderr, "Aviso: nao foi possivel abrir %s\n", caminho);
        } else {
            lidos++;
            totalPalavras += n;
        }
    }
    printf("Arquivos lidos: %d/%d | Palavras processadas: %ld\n\n", lidos, numDocs, totalPalavras);

    /* Loop de comandos: prefixo <texto> | buscar <palavra> | raiox <palavra> | sair */
    char linha[MAX_LINHA];
    char comando[MAX_PALAVRA];
    char arg[MAX_PALAVRA];

    printf("Comandos: prefixo <texto> | buscar <palavra> | raiox <palavra> | sair\n> ");
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        comando[0] = '\0';
        arg[0] = '\0';
        sscanf(linha, "%63s %63s", comando, arg);   // separa a primeira e a segunda palavra da linha

        if (strcmp(comando, "sair") == 0) break;

        normalizar(arg);

        if (comando[0] == '\0') {
            // linha em branco: nao faz nada
        } else if (arg[0] == '\0') {
            printf("Faltou o texto. Exemplo: %s livro\n", comando);

        } else if (strcmp(comando, "prefixo") == 0) {
            NoTrie* no = buscarPrefixo(raiz, arg);
            if (no == NULL) {
                printf("Nenhuma palavra com o prefixo \"%s\".\n", arg);
            } else {
                char buffer[MAX_PALAVRA];
                strcpy(buffer, arg);
                int contador = 0;
                printf("Sugestoes para \"%s\":\n", arg);
                sugerirAutocomplete(no, buffer, (int) strlen(arg), &contador);
            }

        } else if (strcmp(comando, "buscar") == 0) {
            NoTrie* no = buscarPalavra(raiz, arg);
            if (no == NULL) {
                printf("A palavra \"%s\" nao aparece em nenhum documento.\n", arg);
            } else {
                printf("\"%s\" aparece em %d documento(s):\n", arg, contarNos(no->docs));
                imprimirDocumentos(no->docs);
            }

        } else if (strcmp(comando, "raiox") == 0) {
            NoTrie* no = buscarPalavra(raiz, arg);
            if (no == NULL) {
                printf("A palavra \"%s\" nao aparece em nenhum documento.\n", arg);
            } else {
                printf("Raio-X de \"%s\": N = %d documento(s) | altura da ABB = %d\n",
                       arg, contarNos(no->docs), alturaABB(no->docs));
            }

        } else {
            printf("Comando invalido. Use: prefixo, buscar, raiox ou sair.\n");
        }
        printf("\n> ");
    }

    liberarTrie(raiz);
    return 0;
}
