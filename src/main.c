#include "ilhaDeLixo.h"

int main(int argc, char *argv[]){
    int profundidadeContainer = atoi(argv[1]);
    int linhas = atoi(argv[2]);
    int colunas = atoi(argv[3]);
    const char *caminho = argv[4];
    
    FILE *arquivo = abrirArquivo(caminho, "r");

    MATRIZ matriz = criarMatriz(linhas, colunas);

    int *vetorSomaDasIlhas = (int *) malloc(linhas * colunas * sizeof(int));
    if (vetorSomaDasIlhas == NULL){
        printf("erro ao criar vetor de soma das ilhas");
        return 1;
    }

    leArquivoAdicionaNaMatriz(arquivo, matriz, linhas, colunas);
    int totalIlhas = verificaQuantidade_e_SomaDasIlhas(matriz, linhas, colunas, vetorSomaDasIlhas);
    printf("%d\n", totalIlhas);

    int vetorProfundidadeDasIlhas[totalIlhas];
    calculaProfundidadeDasIlhas(vetorSomaDasIlhas, totalIlhas, vetorProfundidadeDasIlhas);
    for (int i=0; i<totalIlhas; i++){
        printf("%d", vetorProfundidadeDasIlhas[i]);
        if(i==totalIlhas-1){
            printf("\n");
        }else{
            printf(" ");
        }
    }

    if(!encontraSolucaoSimples(profundidadeContainer, vetorProfundidadeDasIlhas, totalIlhas)){
        No **matrizBoolena = criaMartrizBooleana(totalIlhas + 1, profundidadeContainer + 1);
        completaMatrizBooleana(matrizBoolena, profundidadeContainer, vetorProfundidadeDasIlhas, totalIlhas);
        VerificaMatrizBooleana(matrizBoolena, profundidadeContainer, vetorProfundidadeDasIlhas, totalIlhas); 
        limpaMatrizBooleana(matrizBoolena, totalIlhas +1);
    } 

    limpaMatriz(matriz, linhas);
    
    free(vetorSomaDasIlhas);
    fclose(arquivo);

    return 0;
}