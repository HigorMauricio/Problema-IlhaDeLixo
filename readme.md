# IlhaDeLixo

Projeto em C desenvolvido para a disciplina "Introdução a Análise de Algoritmos" (USP). O programa identifica "ilhas" (regiões conectadas não nulas) em uma matriz, soma seus valores, converte essas somas em "profundidades" e tenta preencher um container (problema mochila).

## Algoritmos Usados
- backtraking;
- Problema da Mochila (Programação Dinâmica).

## Estrutura
- include/ilhaDeLixo.h — cabeçalho com tipos e protótipos  
- src/main.c — função main / fluxo principal  
- src/ilhaDeLixo.c — implementação das funções  
- Makefile — regras de build

## Requisitos
- gcc (MinGW/MSYS2 no Windows ou WSL)  
- make

## Compilar
No diretório do projeto:
```bash
make ou mingw32-make
```
Gera o executável `IlhaDeLixo`.

*make é para linux e mingw32-make para windows*

## Uso
Argumentos:
1. profundidade do container (int)  
2. número de linhas (int)  
3. número de colunas (int)  
4. caminho para o arquivo de entrada

Exemplo:
```bash
./IlhaDeLixo 10 5 5 matriz.txt
```

## Formato do arquivo de entrada
Texto com `linhas * colunas` inteiros separados por espaços ou quebras de linha (lido linha a linha). Um exemplo pode ser visto no arquivo matrizExemplo.txt

## Saída
- Primeira linha: número total de ilhas.  
- Segunda linha: profundidades de cada ilha (separadas por espaço).  
- Uma combinação de profundidades das ilhas que de exatamente a soma da profundidade do container.

## Exemplo com a matrizExemplo.txt
### Entrada:
```
./ilhaDeLixo 25 8 8 matrizExemplo.txt
```

### Saída:
```
8
5 6 14 3 4 12 2 2
14 6 5
```


