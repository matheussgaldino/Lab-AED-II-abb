#include <stdio.h>    // printf, fopen, fgetc, fgets, sscanf, snprintf...
#include <stdlib.h>   // malloc, calloc, free, atoi, EXIT_FAILURE
#include <string.h>   // strcmp, strcpy, strlen
#include <ctype.h>    // isspace e tolower
#include "trie.h"     // Trie (e, junto, a ABB)
#include "busca.h"    // buscarAND e benchmarkBuscaLinear

#define NUM_DOCS_PADRAO 100   // quantos livros ler se nao for passado nada na linha de comando
#define MAX_PALAVRA 64        // tamanho maximo de uma palavra (63 letras + '\0')
#define MAX_CAMINHO 256       // tamanho maximo do nome do arquivo
#define MAX_LINHA 256         // tamanho maximo da linha digitada no menu

/* Carrega o conteudo bruto do arquivo para um buffer em memoria (usado no benchmark). */
char* carregarTextoBruto(const char* caminho) {
    FILE* f = fopen(caminho, "rb");                        // abre o arquivo para leitura em modo binario
    if (f == NULL) return NULL;                            // nao conseguiu abrir

    fseek(f, 0, SEEK_END);                                 // vai para o final do arquivo
    long tamanho = ftell(f);                               // a posicao no final = tamanho em bytes
    if (tamanho < 0) {                                     // ftell deu erro
        fclose(f);                                         // fecha o arquivo
        return NULL;                                       // e desiste
    }                                                      // fim do if
    rewind(f);                                             // volta para o comeco do arquivo

    char* buffer = (char*) malloc((size_t) tamanho + 1);   // reserva memoria para o texto + 1 para o '\0'
    if (buffer == NULL) {                                  // sem memoria
        fclose(f);                                         // fecha o arquivo
        return NULL;                                       // e desiste
    }                                                      // fim do if

    size_t lidos = fread(buffer, 1, (size_t) tamanho, f);  // le o arquivo inteiro de uma vez
    buffer[lidos] = '\0';                                  // fecha a string no fim do que foi lido
    fclose(f);                                             // fecha o arquivo
    return buffer;                                         // devolve o texto (quem chamou da free depois)
}                                                          // fim de carregarTextoBruto

// Le um arquivo, separa as palavras e insere cada uma na Trie com o doc_id.
// Devolve quantas palavras leu, ou -1 se nao conseguiu abrir o arquivo.
int processarArquivo(const char* caminho, NoTrie* raiz, int doc_id) {
    FILE* f = fopen(caminho, "r");                         // abre o arquivo para leitura
    if (f == NULL) return -1;                              // erro ao abrir

    char palavra[MAX_PALAVRA];                             // buffer da palavra sendo montada
    int tam = 0;                                           // tamanho atual da palavra
    int total = 0;                                         // total de palavras lidas no arquivo
    int c;                                                 // caractere lido (int, porque EOF = -1)

    while ((c = fgetc(f)) != EOF) {                        // le um caractere por vez ate o fim do arquivo
        unsigned char uc = (unsigned char) c;              // unsigned para isspace/tolower funcionarem com acentos

        if (isspace(uc)) {                                 // espaco, \n ou tab: terminou uma palavra
            if (tam > 0) {                                 // so se tinha palavra montada
                palavra[tam] = '\0';                       // fecha a string
                inserirPalavra(raiz, palavra, doc_id);     // insere na Trie (e o doc na ABB da palavra)
                total++;                                   // conta mais uma palavra
                tam = 0;                                   // zera para a proxima palavra
            }                                              // fim do if
        } else {                                           // nao e espaco
            char l = (char) tolower(uc);                   // passa para minuscula
            if (l >= 'a' && l <= 'z' && tam < MAX_PALAVRA - 1) {  // so guarda letras a-z, se couber
                palavra[tam++] = l;                        // guarda a letra e avanca
            }                                              // fim do if (pontuacao, numeros e acentos sao descartados)
        }                                                  // fim do if/else
    }                                                      // fim do while

    if (tam > 0) {                                         // sobrou a ultima palavra (arquivo sem espaco no final)
        palavra[tam] = '\0';                               // fecha a string
        inserirPalavra(raiz, palavra, doc_id);             // insere na Trie
        total++;                                           // conta
    }                                                      // fim do if

    fclose(f);                                             // fecha o arquivo
    return total;                                          // devolve quantas palavras foram lidas
}                                                          // fim de processarArquivo

// Deixa o texto digitado no mesmo formato da indexacao: minusculas e so a-z.
void normalizar(char* s) {
    int j = 0;                                             // j = posicao onde escreve
    for (int i = 0; s[i] != '\0'; i++) {                   // i = posicao onde le
        char l = (char) tolower((unsigned char) s[i]);     // passa para minuscula
        if (l >= 'a' && l <= 'z') s[j++] = l;              // se for letra, mantem (compacta na propria string)
    }                                                      // fim do for
    s[j] = '\0';                                           // fecha a string no novo tamanho
}                                                          // fim de normalizar

// Busca uma palavra COMPLETA: o prefixo existe e o no e fim de palavra.
NoTrie* buscarPalavra(NoTrie* raiz, const char* palavra) {
    NoTrie* no = buscarPrefixo(raiz, palavra);             // desce pela Trie seguindo as letras
    if (no != NULL && no->ehFimDePalavra) return no;       // existe e e palavra de verdade: devolve o no
    return NULL;                                           // nao existe ou e so prefixo (ex: "ger")
}                                                          // fim de buscarPalavra

int main(int argc, char* argv[]) {                         // argc = quantidade de argumentos, argv = os argumentos
    int numDocs = NUM_DOCS_PADRAO;                         // por padrao le 100 documentos
    if (argc > 1) numDocs = atoi(argv[1]);                 // se passou um numero (ex: busca.exe 50), usa ele

    NoTrie* raiz = criarNoTrie();                          // cria a raiz da Trie (vazia)
    char** textosBrutos = (char**) calloc((size_t) (numDocs + 1), sizeof(char*));  // vetor de textos, tudo NULL (+1 porque os docs vao de 1 a numDocs)
    if (textosBrutos == NULL) {                            // calloc falhou
        fprintf(stderr, "Erro: falha de alocacao de memoria.\n");  // avisa
        return EXIT_FAILURE;                               // encerra com erro
    }                                                      // fim do if

    int lidos = 0;                                         // quantos arquivos foram lidos com sucesso
    long totalPalavras = 0;                                // total de palavras (ocorrencias) de todos os arquivos
    for (int i = 1; i <= numDocs; i++) {                   // para cada documento; i sera o doc_id
        char caminho[MAX_CAMINHO];                         // string com o nome do arquivo
        snprintf(caminho, sizeof(caminho), "livros/livro_%03d.txt", i);  // monta o nome; %03d completa com zeros (1 -> 001)

        int n = processarArquivo(caminho, raiz, i);        // le o arquivo e indexa as palavras com doc_id = i
        if (n < 0) {                                       // nao conseguiu abrir
            fprintf(stderr, "Aviso: nao foi possivel abrir %s\n", caminho);  // avisa e segue
        } else {                                           // leu com sucesso
            lidos++;                                       // conta o arquivo
            totalPalavras += n;                            // soma as palavras dele
            textosBrutos[i] = carregarTextoBruto(caminho); // guarda o texto inteiro (so para o benchmark)
        }                                                  // fim do if/else
    }                                                      // fim do for

    printf("Arquivos lidos: %d/%d | Ocorrencias: %ld | Palavras unicas na Trie: %d\n\n",  // estatisticas
           lidos, numDocs, totalPalavras, contarPalavrasUnicas(raiz));                      // %ld porque totalPalavras e long

    char linha[MAX_LINHA];                                 // linha inteira digitada pelo usuario
    char comando[MAX_PALAVRA];                             // 1a palavra: o comando
    char arg1[MAX_PALAVRA];                                // 2a palavra: primeiro argumento
    char arg2[MAX_PALAVRA];                                // 3a palavra: segundo argumento

    printf("Comandos:\n");                                 // mostra o menu
    printf("  prefixo <texto>\n");                         // autocompletar
    printf("  buscar <palavra>\n");                        // docs e frequencias de uma palavra
    printf("  raiox <palavra>\n");                         // N e altura da ABB da palavra
    printf("  and <palavra1> <palavra2>\n");               // docs com as duas palavras
    printf("  benchmark <palavra1> <palavra2>\n");         // indice x varredura linear
    printf("  sair\n> ");                                  // sair e o prompt "> "

    while (fgets(linha, sizeof(linha), stdin) != NULL) {   // le uma linha do teclado (para no fim da entrada)
        comando[0] = '\0';                                 // limpa o comando da rodada anterior
        arg1[0] = '\0';                                    // limpa o argumento 1
        arg2[0] = '\0';                                    // limpa o argumento 2
        sscanf(linha, "%63s %63s %63s", comando, arg1, arg2);  // separa a linha em ate 3 palavras (%63s nao estoura o vetor)

        if (strcmp(comando, "sair") == 0) break;           // comando sair: sai do loop

        normalizar(arg1);                                  // argumento 1 em minusculas, so a-z
        normalizar(arg2);                                  // argumento 2 em minusculas, so a-z

        if (comando[0] == '\0') {                          // nao digitou nada
            // linha em branco
        } else if (strcmp(comando, "prefixo") == 0) {      // comando prefixo
            if (arg1[0] == '\0') {                         // faltou o texto
                printf("Uso: prefixo <texto>\n");          // mostra como usar
            } else {                                       // tem o texto
                NoTrie* no = buscarPrefixo(raiz, arg1);    // acha o no do fim do prefixo
                if (no == NULL) {                          // nenhuma palavra comeca assim
                    printf("Nenhuma palavra com o prefixo \"%s\".\n", arg1);  // avisa
                } else {                                   // o prefixo existe
                    char buffer[MAX_PALAVRA];              // onde as palavras vao ser montadas
                    strcpy(buffer, arg1);                  // copia o prefixo para o inicio do buffer
                    int contador = 0;                      // nenhuma sugestao impressa ainda
                    printf("Sugestoes para \"%s\":\n", arg1);  // titulo
                    sugerirAutocomplete(no, buffer, (int) strlen(arg1), &contador);  // DFS a partir do no; nivel = tamanho do prefixo
                }                                          // fim do if/else
            }                                              // fim do if/else

        } else if (strcmp(comando, "buscar") == 0) {       // comando buscar
            if (arg1[0] == '\0') {                         // faltou a palavra
                printf("Uso: buscar <palavra>\n");         // mostra como usar
            } else {                                       // tem a palavra
                NoTrie* no = buscarPalavra(raiz, arg1);    // procura a palavra completa na Trie
                if (no == NULL) {                          // nao existe
                    printf("A palavra \"%s\" nao aparece em nenhum documento.\n", arg1);  // avisa
                } else {                                   // existe
                    printf("\"%s\" aparece em %d documento(s):\n", arg1, contarNos(no->docs));  // quantos docs (nos da ABB)
                    imprimirDocumentos(no->docs);          // lista doc e frequencia em ordem crescente
                }                                          // fim do if/else
            }                                              // fim do if/else

        } else if (strcmp(comando, "raiox") == 0) {        // comando raiox
            if (arg1[0] == '\0') {                         // faltou a palavra
                printf("Uso: raiox <palavra>\n");          // mostra como usar
            } else {                                       // tem a palavra
                NoTrie* no = buscarPalavra(raiz, arg1);    // procura a palavra completa
                if (no == NULL) {                          // nao existe
                    printf("A palavra \"%s\" nao aparece em nenhum documento.\n", arg1);  // avisa
                } else {                                   // existe
                    printf("Raio-X de \"%s\": N = %d documento(s) | altura da ABB = %d\n",  // diagnostico da ABB
                           arg1, contarNos(no->docs), alturaABB(no->docs));                 // N = nos, e a altura
                }                                          // fim do if/else
            }                                              // fim do if/else

        } else if (strcmp(comando, "and") == 0) {          // comando and
            if (arg1[0] == '\0' || arg2[0] == '\0') {      // faltou alguma palavra
                printf("Uso: and <palavra1> <palavra2>\n"); // mostra como usar
            } else {                                       // tem as duas palavras
                NoTrie* no1 = buscarPalavra(raiz, arg1);   // no da palavra 1 (ou NULL)
                NoTrie* no2 = buscarPalavra(raiz, arg2);   // no da palavra 2 (ou NULL)
                NoABB* abb1 = (no1 != NULL) ? no1->docs : NULL;  // ABB da palavra 1, ou NULL se nao existe
                NoABB* abb2 = (no2 != NULL) ? no2->docs : NULL;  // ABB da palavra 2, ou NULL se nao existe
                printf("Intersecao de \"%s\" e \"%s\":\n", arg1, arg2);  // titulo
                buscarAND(abb1, abb2);                     // faz a intersecao e imprime
            }                                              // fim do if/else

        } else if (strcmp(comando, "benchmark") == 0) {    // comando benchmark
            if (arg1[0] == '\0' || arg2[0] == '\0') {      // faltou alguma palavra
                printf("Uso: benchmark <palavra1> <palavra2>\n");  // mostra como usar
            } else {                                       // tem as duas palavras
                benchmarkBuscaLinear(raiz, textosBrutos, numDocs, arg1, arg2);  // compara indice x linear
            }                                              // fim do if/else

        } else {                                           // nenhum comando conhecido
            printf("Comando invalido. Use: prefixo, buscar, raiox, and, benchmark ou sair.\n");  // avisa
        }                                                  // fim da cadeia de if/else
        printf("\n> ");                                    // mostra o prompt de novo
    }                                                      // fim do while (volta a ler outra linha)

    for (int i = 1; i <= numDocs; i++) {                   // para cada documento
        free(textosBrutos[i]);                             // libera o texto (free(NULL) nao faz nada)
    }                                                      // fim do for
    free(textosBrutos);                                    // libera o vetor de textos
    liberarTrie(raiz);                                     // libera a Trie inteira (e todas as ABBs)
    return 0;                                              // fim do programa com sucesso
}                                                          // fim de main
