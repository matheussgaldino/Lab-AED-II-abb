# Lab-AED-II-abb
projeto lab de aed II, abb e busca de arquivos textuais


Atualizações semana 01:
Observações sobre o que foi feito:

inserirPalavra não recebe doc_id. É a principal adaptação, e os protótipos no .h precisam ser atualizados junto.
sugerirAutocomplete não precisa mudar.
A normalização descarta acentos ("não" vira "no"). Se isso atrapalhar o tema, decidam uma regra antes de indexar.
O limite de sugestões e o tamanho do alfabeto estão em constantes no trie.h.
Como os arquivos são lidos em ordem crescente, os doc_id entram em ordem na ABB e a árvore tende a virar uma lista (altura próxima de contarNos). Vale registrar isso no relatório

Criar as funções inserirDocumento, buscarDocumento, imprimirDocumentos, alturaABB, contarNos (mais liberarABB).
Em trie.h: incluir abb.h e ativar o campo NoABB *docs;.
Em criarNoTrie: inicializar docs = NULL.
Em liberarTrie: chamar liberarABB(no->docs) antes do free.
Em inserirPalavra: receber o doc_id e, ao final, fazer atual->docs = inserirDocumento(atual->docs, doc_id);.
Em main.c: passar o doc_id (o i do laço) para processarArquivo e daí para inserirPalavra.
Diagnóstico: imprimir alturaABB e contarNos para algumas palavras.