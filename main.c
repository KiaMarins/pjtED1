#include <stdio.h>
#include <stdlib.h>
#include "cabecalho.h"

int main()
{
    BlocoMinerado *blockchain = NULL;
    unsigned int carteiraOriginal[256] = {0};
    MTRand rand = seedRand(1234567); //semente de geracao aleatoria

    int rodar = 1;
    unsigned int op;

    //var auxiliares
    unsigned int numBloco;
    int n, p, q, endereco;

    while (rodar)
    {
        printf("1. Imprimir todos os campos de um bloco\n");
        printf("2. Imprimir quantidade de transacoes por bloco (do ultimo ao primeiro)\n");
        printf("3. Imprimir n primeiros blocos de um endereco minerador\n");
        printf("4. Executar rollback (desfazer transacoes de p ate q)\n");
        printf("5. Copiar, ordenar por nonce e imprimir n blocos\n");
        printf("6. Imprimir blocos agrupados por endereco minerador\n");
        printf("7. Desalocar blockchain e encerrar\n");
        printf("0. Sair sem desalocar\n");
        printf("------------------------------------------------------------------------------\n");
        printf("Escolha uma opcao: ");
        scanf("%u", &op);

        switch (op)
        {
            case 1:
                printf("Informe o numero do bloco: ");
                scanf("%u", &numBloco);
                imprimeInformacaoBloco(blockchain, numBloco);
                break;

            case 2:
                imprimeTransacaoBloco(blockchain);
                break;

            case 3:
                printf("Informe o valor de n: ");
                scanf("%d", &n);
                printf("Informe o endereco minerador (0 a 255): ");
                scanf("%d", &endereco);
                imprimeAteN(blockchain, n, endereco);
                break;

            case 4:
                printf("Informe o bloco p (inicio do rollback): ");
                scanf("%d", &p);
                printf("Informe o bloco q (fim do rollback): ");
                scanf("%d", &q);
                rollback(blockchain, carteiraOriginal, p, q);
                break;

            case 5:
                printf("Informe a quantidade de blocos (n): ");
                scanf("%d", &n);
                copiaOrdenaImprimeNonce(blockchain, n);
                break;

            case 6:
                printf("Informe o endereco minerador (-1 para todos): ");
                scanf("%d", &endereco);
                imprimeBlocosPorEndereco(blockchain, endereco);
                break;

            case 7:
                desalocaBlockchain(&blockchain);
                rodar = 0;
                break;

            case 0:
                rodar = 0;
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }
    }

    return 0;
}