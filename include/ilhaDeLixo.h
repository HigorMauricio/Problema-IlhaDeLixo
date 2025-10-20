#ifndef ILHADELIXO_H
#define ILHADELIXO_H
#include <stdio.h>
#include <stdlib.h>

#define MATRIZ int **
#define TRUE 1
#define FALSE 0
#define BOOL int

typedef struct {
    BOOL existe;
    BOOL pertence;
} No;

FILE *abrirArquivo(const char *caminho, const char *modo);
MATRIZ criarMatriz(int linhas, int colunas);
void limpaMatriz(MATRIZ matriz, int linhas);
void leArquivoAdicionaNaMatriz(FILE *arquivo, MATRIZ matriz, int linhas, int colunas);
BOOL posicaoValida(MATRIZ matriz, int posicaoLinhaAtual, int posicaoColunaAtual, int linhasMaximas, int colunasMaximas);
int somaIlha(MATRIZ matriz, int posicaoLinhaAtual, int posicaoColunaAtual, int linhasMaximas, int colunasMaximas);
int verificaQuantidade_e_SomaDasIlhas(MATRIZ matriz, int linhas, int colunas, int *vetorDeArmazenagem);
void calculaProfundidadeDasIlhas(int *vetorComSoma, int tamanhoMaximo, int *vetorDeProfundidades);
BOOL encontraSolucaoSimples(int tamanhoContainer, int *vetorComProfundidades, int tamanhoDoVetor);
No **criaMartrizBooleana(int linhas, int colunas);
void completaMatrizBooleana(No **matrizBooleana, int tamanhoMochila, int *vetorComProfundidades, int tamanhoDoVetor);
void VerificaMatrizBooleana(No **matrizBooleana, int tamanhoMochila, int *vetorComProfundidades, int tamanhoDoVetor);
void limpaMatrizBooleana(No **matriz, int linhas);

#endif