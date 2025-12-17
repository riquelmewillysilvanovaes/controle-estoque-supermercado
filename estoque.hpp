#include <stdio.h>
#include <stdlib.h>
#include <time.h>


#define NOME 50
#define EAN 9
#define TAM_INICIAL 2
#define TAM_MAX 100
#define MAX_PRODUTOS 10000

/* ===== STRUCT PRODUTO ===== */
typedef struct
{
    char nome[NOME];
    char marca[50];
    char codigo[EAN];
    int quantidade;
    float preco;
    int ativo;
} Produto;

/* ===== STRUCT ESTOQUE ===== */

typedef struct
{
    Produto produtos[MAX_PRODUTOS];
    char matriz[TAM_MAX][TAM_MAX][NOME];
    int total;
    int tamanho;
} Estoque;

/* ===== GERA CÓDIGO EAN-8 SIMPLES ===== */
void gerarEAN8(char codigo[]);
void paraMinusculo(char texto[]);
/* ===== INICIALIZA ESTOQUE ===== */
Estoque inicializarEstoque();
/* ===== ADICIONAR PRODUTO ===== */
Estoque adicionarProduto(Estoque e, Produto p);
/* ===== MOSTRAR PRODUTOS ===== */
void mostrarProdutos(Estoque e);
/* ===== MOSTRAR MATRIZ ===== */
void mostrarMatriz(Estoque e);
/* ===== SALVAR EM ARQUIVO ===== */
void salvarEmArquivo(Estoque e);
int mesmoTexto(char a[], char b[]);
int buscarProduto(Estoque e, char nome[], char marca[]);
