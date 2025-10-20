#include "ilhaDeLixo.h"

FILE *abrirArquivo(const char *caminho, const char *modo){
    FILE *arquivo = fopen(caminho, modo);
    if (arquivo == NULL){
        printf("Erro ao abrir arquivo");
        exit(1);
    } else{
        return arquivo;
    }
}

MATRIZ criarMatriz(int linhas, int colunas){
    MATRIZ matriz = (MATRIZ) malloc(linhas * sizeof(int *));
    if (matriz == NULL){
        printf("Erro na alocacao de memoria das linhas da matriz\n");
        exit(1);
    } 
    for (int i=0; i < linhas; i++){
        matriz[i] = (int *) malloc(colunas * sizeof(int));

        if(matriz[i] == NULL){
            printf("Erro na alocacao de memoria das colunas matriz\n");
            exit(1);
        }
    }

    return matriz;
}

void limpaMatriz(MATRIZ matriz, int linhas){
    for(int l=0; l < linhas; l++){
        free(matriz[l]);
    }
    free(matriz);
}

void leArquivoAdicionaNaMatriz(FILE *arquivo, MATRIZ matriz, int linhas, int colunas){
    for(int l=0; l < linhas; l++){
        for(int c=0; c < colunas; c++){
            int valor;
            fscanf(arquivo, "%d", &valor);
            matriz[l][c] = valor;
        }
    }
}

BOOL posicaoValida(MATRIZ matriz, int posicaoLinhaAtual, int posicaoColunaAtual, int linhasMaximas, int colunasMaximas){
    if(posicaoLinhaAtual >= 0 && posicaoLinhaAtual < linhasMaximas && posicaoColunaAtual >=0 && posicaoColunaAtual < colunasMaximas){
        if(matriz[posicaoLinhaAtual][posicaoColunaAtual] != 0){
            return TRUE;
        }
    }
    
    return FALSE;
}

int somaIlha(MATRIZ matriz, int posicaoLinhaAtual, int posicaoColunaAtual, int linhasMaximas, int colunasMaximas){
    int soma = 0;
    if(posicaoValida(matriz, posicaoLinhaAtual, posicaoColunaAtual, linhasMaximas, colunasMaximas)){
        soma = matriz[posicaoLinhaAtual][posicaoColunaAtual];
        matriz[posicaoLinhaAtual][posicaoColunaAtual] = 0;
        //direita
        if(posicaoValida(matriz, posicaoLinhaAtual, posicaoColunaAtual+1, linhasMaximas, colunasMaximas)){
            soma += somaIlha(matriz, posicaoLinhaAtual, posicaoColunaAtual+1, linhasMaximas, colunasMaximas);
        }
        //baixo
        if(posicaoValida(matriz, posicaoLinhaAtual+1, posicaoColunaAtual, linhasMaximas, colunasMaximas)){
            soma += somaIlha(matriz, posicaoLinhaAtual+1, posicaoColunaAtual, linhasMaximas, colunasMaximas);
        }
        //esquerda
        if(posicaoValida(matriz, posicaoLinhaAtual, posicaoColunaAtual-1, linhasMaximas, colunasMaximas)){
            soma += somaIlha(matriz,posicaoLinhaAtual, posicaoColunaAtual-1, linhasMaximas, colunasMaximas);
        }
        // cima
        if(posicaoValida(matriz, posicaoLinhaAtual-1, posicaoColunaAtual, linhasMaximas, colunasMaximas)){
            soma += somaIlha(matriz, posicaoLinhaAtual-1, posicaoColunaAtual, linhasMaximas, colunasMaximas);
        }
    }else{
        return 0;
    }

    return soma;
}

int verificaQuantidade_e_SomaDasIlhas(MATRIZ matriz, int linhas, int colunas, int *vetorDeArmazenagem){
    int ilhas = 0;
    for(int l=0; l<linhas; l++){
        for(int c=0; c<colunas; c++){
            if(matriz[l][c] != 0){
                int soma = somaIlha(matriz, l, c, linhas, colunas);
                vetorDeArmazenagem[ilhas] = soma;
                ilhas ++;
            }
        }
    }

    return ilhas;
}

void calculaProfundidadeDasIlhas(int *vetorComSoma, int tamanhoMaximo, int *vetorDeProfundidades){
    int profundidade;
    for(int i=0; i<tamanhoMaximo; i++){
        float valor = vetorComSoma[i];
        float profundidadeFloat = valor/6;

        if(profundidadeFloat > 0 && profundidadeFloat < 1){
            profundidade = 1;
        } else{
            profundidade = (int)profundidadeFloat;
        }

        vetorDeProfundidades[i] = profundidade;
    }
}

BOOL encontraSolucaoSimples(int tamanhoContainer, int *vetorComProfundidades, int tamanhoDoVetor){
    for(int i=0; i<tamanhoDoVetor; i++){
        if(vetorComProfundidades[i] == tamanhoContainer){
            printf("%d\n", vetorComProfundidades[i]);
            return TRUE;
        }
    }
    return FALSE;
}

No **criaMartrizBooleana(int linhas, int colunas){
    No **matrizBooleana = (No**) malloc(linhas * sizeof( No *));
    for (int c=0; c<linhas; c++){
        matrizBooleana[c] = (No *) malloc(colunas * sizeof(No));
    }

    return matrizBooleana;
}

void completaMatrizBooleana(No **matrizBooleana, int tamanhoMochila, int *vetorComProfundidades, int tamanhoDoVetor){
    for (int l = 0; l <= tamanhoDoVetor; l++) {
        for (int c = 0; c <= tamanhoMochila; c++) {
            matrizBooleana[l][c].existe = FALSE;
            matrizBooleana[l][c].pertence = FALSE;
        }
    }

    matrizBooleana[0][0].existe = TRUE;
    for (int i=1; i<=tamanhoMochila; i++){
        matrizBooleana[0][i].existe = FALSE;
    }

    for(int l=1; l<=tamanhoDoVetor; l++){
        for(int c=0; c<=tamanhoMochila; c++){
            matrizBooleana[l][c].existe = FALSE;
            if(matrizBooleana[l-1][c].existe == TRUE){
                matrizBooleana[l][c].existe = TRUE;
                matrizBooleana[l][c].pertence = FALSE;
            } else{
                if(c - vetorComProfundidades[l-1] >= 0){
                    if(matrizBooleana[l-1][c - vetorComProfundidades[l-1]].existe == TRUE){
                        matrizBooleana[l][c].existe = TRUE;
                        matrizBooleana[l][c].pertence = TRUE;
                    }
                }
            }
        }
    }
}

void VerificaMatrizBooleana(No **matrizBooleana, int tamanhoMochila, int *vetorComProfundidades, int tamanhoDoVetor){
    int vetorSolucao[tamanhoDoVetor];
    int selecionados = 0;
    int ContadorDeIndex = 0;
    if(matrizBooleana[tamanhoDoVetor][tamanhoMochila].existe == 0){
        printf("Nao ha resposta valida!");
        return;
    } else{
        for(int l=tamanhoDoVetor; l>= 1; l--){
            if(matrizBooleana[l][tamanhoMochila].pertence){
                vetorSolucao[ContadorDeIndex] = vetorComProfundidades[l-1];
                ContadorDeIndex++;
                selecionados ++;
                tamanhoMochila -= vetorComProfundidades[l-1];
            }
        }
        for(int i=0; i<selecionados; i++){
            printf("%d", vetorSolucao[i]);
            if(i==selecionados-1){
                printf("\n");
            }else{
                printf(" ");
            }
        }
    }
}

void limpaMatrizBooleana(No **matriz, int linhas){
    for(int i=0; i<linhas; i++){
        free(matriz[i]);
    }
    free(matriz);
}