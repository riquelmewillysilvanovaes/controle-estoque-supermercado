#include <stdio.h>
#include "estoque.hpp"

/* ===== GERA CÓDIGO EAN-8 SIMPLES ===== */
void gerarEAN8(char codigo[])
{
    int soma = 0;
    int i;

    for (i = 0; i < 7; i++)
    {
        codigo[i] = (rand() % 10) + 48; // 48 = '0'
        soma = soma + (codigo[i] - 48);
    }

    codigo[7] = (soma % 10) + 48;
    codigo[8] = '\0';
}
void paraMinusculo(char texto[])
{
    int i = 0;

    while (texto[i] != '\0')
    {
        if (texto[i] >= 'A' && texto[i] <= 'Z')
        {
            texto[i] = texto[i] + 32;
        }
        i++;
    }
}

/* ===== INICIALIZA ESTOQUE ===== */
Estoque inicializarEstoque()
{
    Estoque e;
    e.total = 0;
    e.tamanho = TAM_INICIAL;
    return e;
}

/* ===== ADICIONAR PRODUTO ===== */

Estoque adicionarProduto(Estoque e, Produto p)
{
    int linha = e.total / e.tamanho;
    int coluna = e.total % e.tamanho;

    if (e.total >= e.tamanho * e.tamanho && e.tamanho < TAM_MAX)
    {
        e.tamanho++;
    }

    e.produtos[e.total] = p;

    int i = 0;
    while (p.nome[i] != '\0')
    {
        e.matriz[linha][coluna][i] = p.nome[i];
        i++;
    }
    e.matriz[linha][coluna][i] = '\0';

    e.total++;
    return e;
}

/* ===== MOSTRAR PRODUTOS ===== */
void mostrarProdutos(Estoque e)
{
    int i;
    if (e.total >= 1)
    {
        for (i = 0; i < e.total; i++)
        {
            printf("\n==============================================================================\n");
            printf("%d - %s |Marca: %s |Cod de Barra: %s | Quantidade: %d | R$ %.2f\n",
                   i + 1,
                   e.produtos[i].nome,
                   e.produtos[i].marca,
                   e.produtos[i].codigo,
                   e.produtos[i].quantidade,
                   e.produtos[i].preco);
            printf("\n==============================================================================\n");
        }
    }
    else
    {
        printf("===================================");
        printf("\nEstoque vazio\n");
        printf("===================================");
    }
}

/* ===== MOSTRAR MATRIZ ===== */
void mostrarMatriz(Estoque e)
{
    int i, j;
    for (i = 0; i < e.tamanho; i++)
    {
        for (j = 0; j < e.tamanho; j++)
        {
            if (e.matriz[i][j][0] == '\0')
                printf("[ --- ] ");
            else
                printf("[  X  ]");
        }
        printf("\n");
    }
}

/* ===== SALVAR EM ARQUIVO ===== */
void salvarEmArquivo(Estoque e)
{
    FILE *arquivo;

    arquivo = fopen("produtos.csv", "w");

    for (int i = 0; i < e.total; i++)
    {
        fprintf(arquivo, "%s %s %s %d %.2f\n",
                e.produtos[i].nome,
                e.produtos[i].marca,
                e.produtos[i].codigo,
                e.produtos[i].quantidade,
                e.produtos[i].preco);
    }

    fclose(arquivo);
}
int mesmoTexto(char a[], char b[])
{
    int i = 0;

    while (a[i] != '\0' || b[i] != '\0')
    {
        if (a[i] != b[i])
            return 0;
        i++;
    }
    return 1;
}
int buscarProduto(Estoque e, char nome[], char marca[])
{
    int i;

    for (i = 0; i < e.total; i++)
    {
        if (mesmoTexto(e.produtos[i].nome, nome) &&
            mesmoTexto(e.produtos[i].marca, marca))
        {
            return i;
        }
    }
    return -1;
}
