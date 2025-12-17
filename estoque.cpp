#include <stdio.h>
#include "estoque.hpp"

/* ===== MAIN ===== */
int main()
{
    srand(time(NULL));

    Estoque estoque;
    estoque = inicializarEstoque();

    int opcao;

    do
    {
        printf("\n1 - Cadastrar Produto");
        printf("\n2 - Listar Produtos");
        printf("\n3 - Mostrar Matriz");
        printf("\n0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1)
        {
            Produto p;
            getchar();

            printf("Nome do produto: ");
            fgets(p.nome, sizeof(p.nome), stdin);
            paraMinusculo(p.nome);

            printf("Marca do produto: ");
            fgets(p.marca, sizeof(p.marca), stdin);
            paraMinusculo(p.marca);

            int posicao = buscarProduto(estoque, p.nome, p.marca);

            if (posicao != -1) // significa que o produto ja existe
            {
                int novaQtd;
                int alterarPreco;

                printf("Produto ja cadastrado!\n");
                printf("Quantidade atual: %d\n", estoque.produtos[posicao].quantidade);

                printf("Quantidade a adicionar: ");
                scanf("%d", &novaQtd);

                estoque.produtos[posicao].quantidade += novaQtd;

                printf("Deseja alterar o preco?\n1 - Sim | 0 - Nao: ");
                scanf("%d", &alterarPreco);

                if (alterarPreco == true)
                {
                    printf("Novo preco: ");
                    scanf("%f", &estoque.produtos[posicao].preco);
                }

                salvarEmArquivo(estoque);
            }
            else
            {
                int escolha;

                printf("1 - Digitar codigo | 2 - Gerar codigo: ");
                scanf("%d", &escolha);

                if (escolha == 1)
                    scanf("%s", p.codigo);
                else
                    gerarEAN8(p.codigo);

                printf("Quantidade: ");
                scanf("%d", &p.quantidade);

                printf("Preco: ");
                scanf("%f", &p.preco);

                p.ativo = 1;

                estoque = adicionarProduto(estoque, p);
                salvarEmArquivo(estoque);
            }
        }
        else if (opcao == 2)
        {
            mostrarProdutos(estoque);
        }
        else if (opcao == 3)
        {
            mostrarMatriz(estoque);
        }

    } while (opcao != 0);

    return 0;
}
