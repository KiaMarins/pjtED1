#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cabecalho.h"

int main()
{
    BlocoMinerado *blockchain = NULL;
    unsigned int carteiraOriginal[256] = {0};
    MTRand rand = seedRand(1234567); //semente de geracao aleatoria

    unsigned proximoNumero = 1;
    unsigned char hashUltimo[SHA256_DIGEST_LENGTH];
    unsigned char hashNovo[SHA256_DIGEST_LENGTH];
    BlocoNaoMinerado pendente;
    int temPendente = 0;   



    memset(hashUltimo, 0, SHA256_DIGEST_LENGTH);

    int rodar = 1;
    unsigned int op=0;

    //var auxiliares
    unsigned int numBloco;
    int n, p, q, endereco;

    while (rodar)
    {
        printf("\n1. Imprimir todos os campos de um bloco\n");
        printf("2. Imprimir quantidade de transacoes por bloco (do ultimo ao primeiro)\n");
        printf("3. Imprimir n primeiros blocos de um endereco minerador\n");
        printf("4. Executar rollback (desfazer transacoes de p ate q)\n");
        printf("5. Copiar, ordenar por nonce e imprimir n blocos\n");
        printf("6. Imprimir blocos agrupados por endereco minerador\n");
        printf("7. Desalocar blockchain e encerrar\n");
        printf("8. Criar bloco nao minerado\n");
        printf("9. Minerar bloco pendente\n");
        printf("0. Sair sem desalocar\n");
        printf("------------------------------------------------------------------------------\n");
        printf("Escolha uma opcao: ");
        scanf("%u", &op);
        if (scanf("%u", &op) != 1) //entrada invalida ou fim da entrada
            break;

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

            case 8:
                if (temPendente) {
                    printf("Ja existe um bloco pendente. Minere-o primeiro (opcao 9).\n");
                    break;
                }
                if (proximoNumero == 1) {
                    pendente = alocaBlocoNaoMinerado(1, NULL);
                    inicializaBlocoGenesis(&pendente, &rand);
                } else {
                    pendente = alocaBlocoNaoMinerado(proximoNumero, hashUltimo);
                    geraTransacoesBloco(&pendente, carteiraOriginal, &rand);
                }
                temPendente = 1;
                printf("Bloco %u criado. Use a opcao 9 para minera-lo.\n", pendente.numero);
                break;

            case 9:
                if (!temPendente) {
                    printf("Nao ha bloco pendente. Crie um com a opcao 8.\n");
                    break;
                }
                mineraBloco(&pendente, hashNovo);                      
                insereBlocoBlockchain(&blockchain, pendente, hashNovo); 
                atualizaCarteira(carteiraOriginal, &pendente);         

                memcpy(hashUltimo, hashNovo, SHA256_DIGEST_LENGTH);
                proximoNumero++;
                temPendente = 0;
                printf("Bloco %u minerado com sucesso (nonce %u).\n",
                       pendente.numero, pendente.nonce);
                break;

            case 0:
                rodar = 0;
                break;

            default:
                printf("\nOp invalida, tente outra \n\n\n");
                break;
        }
    }

    return 0;
}
