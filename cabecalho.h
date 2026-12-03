//prototipos
#include <openssl/sha.h>
#include "mtwister.h"
#include "blockchain.c"

typedef struct {
    unsigned int numero;
    unsigned int nonce;
    unsigned char data[184];
    unsigned char hashAnterior[SHA256_DIGEST_LENGTH];
} BlocoNaoMinerado;

typedef struct BlocoMinerado {
    BlocoNaoMinerado bloco;
    unsigned char hash[SHA256_DIGEST_LENGTH];
    struct BlocoMinerado *proximo;
} BlocoMinerado;

void imprimeInformacaoBloco(BlocoMinerado *inicio, unsigned int numBloco);

void imprimeTransacaoBloco(BlocoMinerado *inicio);

void imprimeAteN(BlocoMinerado *inicio, int n, int endereco);

void rollback(BlocoMinerado *inicio, unsigned int carteiraOriginal[256], int p, int q);

void copiaOrdenaImprimeNonce(BlocoMinerado *inicio, int n);

void imprimeBlocosPorEndereco(BlocoMinerado *inicio, int endereco);

void desalocaBlockchain(BlocoMinerado **inicio);

void desalocaBlocoNaoMinerado(BlocoNaoMinerado **aux);

unsigned long geraAleatorio(MTRand *rand, unsigned long p, unsigned long q);

void calculaSHA256(BlocoNaoMinerado *bloco, unsigned char *hashResult);

int mineraBloco(BlocoNaoMinerado *bloco, unsigned char *hashResult);

void inicializaBlocoGenesis(BlocoNaoMinerado *bloco, MTRand *rand);

void geraTransacoesBloco(BlocoNaoMinerado *bloco, unsigned int carteira[256], MTRand *rand);

void insereBlocoBlockchain(BlocoMinerado **inicio, BlocoNaoMinerado bloco, unsigned char hash[SHA256_DIGEST_LENGTH]);

void atualizaCarteira(unsigned int carteira[256], BlocoNaoMinerado *bloco);

void salvaArquivoBlockchain(BlocoMinerado *inicio, const char *nomeArquivo);

BlocoNaoMinerado alocaBlocoNaoMinerado(unsigned int numero, const unsigned char hashAnterior[SHA256_DIGEST_LENGTH]);

BlocoMinerado* alocaBlocoMinerado(BlocoNaoMinerado bloco, const unsigned char hash[SHA256_DIGEST_LENGTH]);