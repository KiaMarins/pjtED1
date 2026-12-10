#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "cabecalho.h"
//as structs sao importadas do cabecalho

//KIA inicio
//Funcao imprime blocoMinerado dado o identificador
void imprimeInformacaoBloco(BlocoMinerado *inicio, unsigned int numBloco)
{
  int i, nunca = 0,j;
	while(inicio != NULL){
		//Nao he ponteiro de ponteiro entao posso me mover com o proprio *inicio
		if(inicio->bloco.numero == numBloco)//achou o identificador
		{//uso -> e depois . pq bloco nao he um ponrteiro, entao uso .
      nunca = 1;
			printf("\nNumero: %u", inicio->bloco.numero);
			printf("\nNonce: %u", inicio->bloco.nonce);
			//imprime a longa data
      if (inicio->bloco.numero == 1)
        printf("\nData: %s", (char *)inicio->bloco.data);//de unsigned para char, evita wrning
      else
      {//assim sai fomatado
        printf("\nTransacoes:");
        for (j = 0; j < 183; j += 3) {
          unsigned char origem = inicio->bloco.data[j];
          unsigned char destino = inicio->bloco.data[j + 1];
          unsigned char valor = inicio->bloco.data[j + 2];

        //se der 3 0's, chegamos ao minerador na vdd
        if (origem == 0 && destino == 0 && valor == 0) {
            break;
        }

        printf("\nOrigem: %u \nDestino: %u \nValor: %u BTC", origem, destino, valor);
    }
      }
      printf("\nMinerador: %u", inicio->bloco.data[183]);
      //termina de imprimir o longa dt

			printf("\nHash anterior: ");
			for(i=0;i<SHA256_DIGEST_LENGTH;i++)
				printf("%02x", inicio->bloco.hashAnterior[i]);

      printf("\nHash: ");
      for(i=0;i<SHA256_DIGEST_LENGTH;i++)
				printf("%02x", inicio->hash[i]);

			printf("\nProximo: %p", (void *)inicio->proximo);//so pra deixar bonito e evitar um warning
			return ;
		}
			inicio=inicio->proximo;
	}
  if(nunca == 0) printf("Nenhum bloco encontrado");
	
	return ;
}

void imprimeTransacaoBloco(BlocoMinerado *inicio)
{
  int transacao =0, j;
  if(inicio == NULL) return ;
  imprimeTransacaoBloco(inicio->proximo);

			printf("\nNumero: %u", inicio->bloco.numero);
			//imprime a longa data
      if (inicio->bloco.numero == 1){
        printf("\nData: %s", inicio->bloco.data); //tem so uma msg
      }
        
      else
      {//assim sai fomatado
        printf("\nTransacoes:");
        for (j = 0; j < 183; j += 3) {
          unsigned char origem = inicio->bloco.data[j];
          unsigned char destino = inicio->bloco.data[j + 1];
          unsigned char valor = inicio->bloco.data[j + 2];

        //se der 3 0's, chegamos ao minerador na vdd
        if (origem == 0 && destino == 0 && valor == 0) {
            break;
        }
        transacao++;
    }
   
    
      }
       printf("\nMinerador: %u", inicio->bloco.data[183]);
      //termina de imprimir o longa dt

    printf("\nTransacoes totais: %d", transacao);
      
	return ;
}

void imprimeAteN(BlocoMinerado *inicio, int n, int endereco)
{
  if(n<0) return ;
  int num = 0, i,j, nunca = 0;
  while(inicio != NULL){
		//Nao he ponteiro de ponteiro entao posso me mover com o proprio *inicio
		if(inicio->bloco.data[183] == endereco)//achou o identificador sem passar n
		{//uso -> e depois . pq bloco nao he um ponrteiro, entao uso .
			printf("\nNumero: %u", inicio->bloco.numero);
			printf("\nNonce: %u", inicio->bloco.nonce);
      nunca = 1;
			//mais complicado imprimir a data
      if (inicio->bloco.numero == 1)
        printf("\nData: %s", inicio->bloco.data); //tem so uma msg
      else
      {//assim sai fomatado
        printf("\nTransacoes:");
        for (j = 0; j < 183; j += 3) {
          unsigned char origem = inicio->bloco.data[j];
          unsigned char destino = inicio->bloco.data[j + 1];
          unsigned char valor = inicio->bloco.data[j + 2];

        //se der 3 0's, chegamos ao minerador na vdd
        if (origem == 0 && destino == 0 && valor == 0) {
            break;
        }

        printf("\nOrigem: %u \nDestino: %u \nValor: %u BTC", origem, destino, valor);
    }
	  }
      printf("\nHash anterior: ");
			for(i=0;i<SHA256_DIGEST_LENGTH;i++)
				printf("%02x", inicio->bloco.hashAnterior[i]);

      printf("\nHash: ");
      for(i=0;i<SHA256_DIGEST_LENGTH;i++)
				printf("%02x", inicio->hash[i]);

			printf("\nProximo: %p", (void *)inicio->proximo);
			num++;
		}
    printf("\nMinerador: %u", inicio->bloco.data[183]);//as vezes faz cast, as vezes nao
		
    if(num<=n) return ;
    inicio=inicio->proximo;
    
	}
  if (nunca == 0) printf("Nada foi achado");
  return ;
}
//KIA final


//Funções Yuri

#define MAX_TRANS 61       //máximo de transações por bloco 
#define POS_MINERADOR 183  //posição do minerador no vetor data
#define RECOMPENSA 50      //bitcoins ganhos ao minerar um bloco

/* protótipos das funções auxiliares  */
static int  contaTransacoes(const BlocoNaoMinerado *b);
static void imprimeHash(const unsigned char *h);
static void imprimeBlocoCompleto(const BlocoMinerado *b);
static int  comparaNonce(const void *a, const void *b);

/*structs usadas em imprimeBlocosPorEndereco*/
typedef struct NoBloco {
  BlocoMinerado *bloco;        //aponta para o bloco da blockchain
  struct NoBloco *prox;
} NoBloco;

typedef struct NoEndereco {
  unsigned char endereco;      //endereço do minerador
  NoBloco *blocos;             //início da sublista
  NoBloco *ultimo;             //fim da sublista
  struct NoEndereco *prox;
} NoEndereco;

static void liberaListaEnderecos(NoEndereco *lista);


/*ROLLBACK*/
void rollback(BlocoMinerado *inicio, unsigned int carteiraOriginal[256], int p, int q){

  //cópia da carteira
  unsigned int aux[256];
  memcpy(aux, carteiraOriginal, sizeof(aux));

  //percorrer lista
  for(BlocoMinerado *b = inicio; b != NULL; b = b->proximo){
    int num = (int)b->bloco.numero;
    if(num < q)
      continue;
    if(num > p)
      break;

    //Desfaz transações
    int n = contaTransacoes(&b->bloco);
    for(int i = 0; i < n; i++){
      unsigned char origem = b->bloco.data[3*i];
      unsigned char destino = b->bloco.data[3*i + 1];
      unsigned char valor = b->bloco.data[3*i + 2];
      aux[origem] += valor; //devolve pra quem mandou
      aux[destino] -= valor; //tira de quem recebeu
    }
    //desfaz recompensa
    aux[b->bloco.data[POS_MINERADOR]] -= RECOMPENSA;
  }

  //mostra a cópia da carteira
  for(int i = 0; i < 256; i++)
    printf("carteira[%d] = %u\n", i, aux[i]);
}


/*Copia, ordena por nonce e imprime*/
void copiaOrdenaImprimeNonce(BlocoMinerado *inicio, int n){
  if(n <= 0) //validação do n
    return;

  BlocoMinerado *vetor = malloc(n * sizeof(BlocoMinerado)); //alocação do vetor
  if(vetor == NULL){
    printf("Erro de alocacao\n");
    return;
  }

  int cont = 0;
  for(BlocoMinerado *b = inicio; b != NULL && cont < n; b = b->proximo){
    vetor[cont] = *b;             //copiar blocos
    vetor[cont].proximo = NULL;   //a cópia não pertence à lista
    cont++;
  }

  qsort(vetor, cont, sizeof(BlocoMinerado), comparaNonce); //ordenação do vetor

  for(int i = 0; i < cont; i++)
    imprimeBlocoCompleto(&vetor[i]);   //imprimir o vetor

  free(vetor);
}


/*Blocos por endereço minerador*/
void imprimeBlocosPorEndereco(BlocoMinerado *inicio, int endereco){
  NoEndereco *lista = NULL;

  //monta a estrutura
  for(BlocoMinerado *b = inicio; b != NULL; b = b->proximo){
    unsigned char m = b->bloco.data[POS_MINERADOR];

    //procura o endereço na lista principal
    NoEndereco *e = lista;
    while(e != NULL && e->endereco != m)
      e = e->prox;

    //se não existe, cria (um nó por endereço)
    if(e == NULL){
      e = calloc(1, sizeof(NoEndereco));
      if(e == NULL){
        liberaListaEnderecos(lista);
        return;
      }
      e->endereco = m;
      e->prox = lista;
      lista = e;
    }

    //insere o bloco no fim da sublista desse endereço
    NoBloco *nb = malloc(sizeof(NoBloco));
    if(nb == NULL){
      liberaListaEnderecos(lista);
      return;
    }
    nb->bloco = b;
    nb->prox = NULL;
    if(e->ultimo != NULL)
      e->ultimo->prox = nb;
    else
      e->blocos = nb;
    e->ultimo = nb;
  }

  //consulta (endereco == -1 imprime todos)
  int achou = 0;
  for(NoEndereco *e = lista; e != NULL; e = e->prox){
    if(endereco != -1 && e->endereco != endereco)
      continue;
    achou = 1;
    printf("=== Endereco %u ===\n", e->endereco);
    for(NoBloco *nb = e->blocos; nb != NULL; nb = nb->prox)
      imprimeBlocoCompleto(nb->bloco);
  }
  if(!achou)
    printf("Nenhum bloco minerado por esse endereco.\n");

  liberaListaEnderecos(lista);
}


/*Desaloca blockchain*/
void desalocaBlockchain(BlocoMinerado **inicio){
  BlocoMinerado *atual = *inicio;
  while(atual != NULL){
    BlocoMinerado *prox = atual->proximo;                    //guarda o próximo antes do free
    printf("Desalocando bloco %u\n", atual->bloco.numero);   //imprime antes de liberar
    free(atual);
    atual = prox;
  }
  *inicio = NULL;
}


/*Desaloca bloco não minerado*/
void desalocaBlocoNaoMinerado(BlocoNaoMinerado **aux){
  if(aux != NULL && *aux != NULL){   //confere se há algo para liberar
    free(*aux);                      //libera o bloco
    *aux = NULL;                     //evita ponteiro pendurado na main
  }
}


/*FUNÇÕES AUXILIARES */

//nº de transações do bloco
static int contaTransacoes(const BlocoNaoMinerado *b){
  if(b->numero == 1)
    return 0;

  int n = MAX_TRANS;
  while(n > 0){
    int i = (n-1) * 3;
    if(b->data[i] || b->data[i+1] || b->data[i+2])
      break;
    n--;
  }
  return n;
}

//compara os nonces (usado pelo qsort)
static int comparaNonce(const void *a, const void *b){
  unsigned int x = ((const BlocoMinerado *)a)->bloco.nonce;
  unsigned int y = ((const BlocoMinerado *)b)->bloco.nonce;
  return (x > y) - (x < y);
}

//imprime um hash em hexadecimal (32 bytes = 64 caracteres)
static void imprimeHash(const unsigned char *h){
  for(int i = 0; i < SHA256_DIGEST_LENGTH; i++)
    printf("%02x", h[i]);
  printf("\n");
}

//imprime todos os dados de um bloco minerado
static void imprimeBlocoCompleto(const BlocoMinerado *b){
  printf("Bloco: %u\n", b->bloco.numero);
  printf("Nonce: %u\n", b->bloco.nonce);

  if(b->bloco.numero == 1){
    printf("Data: %.183s\n", (const char *)b->bloco.data);
  } else {
    int n = contaTransacoes(&b->bloco);
    printf("Transacoes (%d):\n", n);
    for(int i = 0; i < n; i++)
      printf("  %u -> %u : %u\n", b->bloco.data[3*i],
             b->bloco.data[3*i + 1], b->bloco.data[3*i + 2]);
  }

  printf("Minerador: %u\n", b->bloco.data[POS_MINERADOR]);
  printf("Hash anterior: "); imprimeHash(b->bloco.hashAnterior);
  printf("Hash: ");          imprimeHash(b->hash);
  printf("-----------------------------\n");
}

//libera a estrutura criada em imprimeBlocosPorEndereco (sublistas e depois os nós de endereço)
static void liberaListaEnderecos(NoEndereco *lista){
  while(lista != NULL){
    NoBloco *nb = lista->blocos;
    while(nb != NULL){
      NoBloco *t = nb;
      nb = nb->prox;       //guarda o próximo antes do free
      free(t);
    }
    NoEndereco *te = lista;
    lista = lista->prox;   
    free(te);
  }
}


//Funções Gabriel

// gera um numero pseudoaleatorio entre p e q (os dois inclusos)
// rand: o mesmo gerador em todas as chamadas (semente 1234567)
unsigned long geraAleatorio(MTRand *rand, unsigned long p, unsigned long q){

  // o resto da divisao fica entre 0 e (q - p)
  // somando p, o resultado cai entre p e q
  unsigned long a = p + genRandLong(rand) % (q - p + 1);

  return a;
}

// Calcula o SHA-256 de um bloco ainda nao minerado.
// bloco: endereco do bloco que sera lido
// hashResult: vetor de 32 posicoes onde o hash e guardado
void calculaSHA256(BlocoNaoMinerado *bloco, unsigned char *hashResult)
{
    // o cast trata a struct como uma sequencia de bytes
    // o sizeof diz quantos bytes ler (o bloco inteiro)
    SHA256((unsigned char *)bloco, sizeof(BlocoNaoMinerado), hashResult);
}
void inicializaBlocoGenesis(BlocoNaoMinerado *bloco, MTRand *rand) {
    bloco->numero = 1;
    bloco->nonce = 0;  // a mineracao vai incrementar depois

    // zera o data antes de copiar a mensagem, senao sobra lixo e muda o hash
    memset(bloco->data, 0, sizeof(bloco->data));
    strcpy((char *)bloco->data, "The Times 03/Jan/2009 Chancellor on brink of second bailout for banks");

    // ultimo byte recebe um valor aleatorio entre 0 e 255
    bloco->data[183] = geraAleatorio(rand, 0, 255);

    // nao existe bloco anterior, entao o hash anterior fica zerado
    memset(bloco->hashAnterior, 0, SHA256_DIGEST_LENGTH);
}
// Minera o bloco: procura um nonce que faça o hash começar com um byte zero
int mineraBloco(BlocoNaoMinerado *bloco, unsigned char *hashResult){
    // calcula o hash com o nonce inicial do bloco
    calculaSHA256(bloco, hashResult);

    // enquanto o primeiro byte do hash não for 0, o bloco não é válido
    while(hashResult[0] != 0)
    {
        bloco -> nonce++;                  // tenta o próximo nonce
        calculaSHA256(bloco, hashResult);  // recalcula o hash com o novo valor
    }

    // saiu do laço, então achou um hash válido
    // (bloco->nonce e hashResult ficam com os valores encontrados)
    return 1;
}
// Limite de valor por transacao (data guarda 1 byte; enunciado: 0 a 50)
#define LIMITE_VALOR 50

// No da lista de enderecos com bitcoins
typedef struct NoSaldo {
    unsigned int endereco;
    unsigned int saldo;
    struct NoSaldo *proximo;
} NoSaldo;

// Estado persistente entre as chamadas
static NoSaldo *listaSaldo = NULL;
static unsigned int tamanhoSaldo = 0;
static int listaIniciada = 0;
static unsigned int ultimoMinerador;

// Soma valor ao endereco na lista; se nao esta, entra no inicio
static void somaNaLista(unsigned int endereco, unsigned int valor)
{
    NoSaldo *n = listaSaldo;
    while (n != NULL && n->endereco != endereco)
        n = n->proximo;

    if (n != NULL)
    {
        n->saldo += valor;
        return;
    }

    NoSaldo *novo = malloc(sizeof(NoSaldo));
    if (novo == NULL)
    {
        printf("Erro de alocacao\n");
        return;
    }
    novo->endereco = endereco;
    novo->saldo = valor;
    novo->proximo = listaSaldo;
    listaSaldo = novo;
    tamanhoSaldo++;
}

// Gera quantidade, minerador e transacoes do bloco (uma chamada por bloco, do 2 ao 500)
void geraTransacoesBloco(BlocoNaoMinerado *bloco, unsigned int carteira[256], MTRand *rand)
{
    // sincroniza a lista com a recompensa do bloco anterior
    if (!listaIniciada)
    {
        for (int i = 0; i < 256; i++)
            if (carteira[i] > 0)
                somaNaLista(i, carteira[i]);
        listaIniciada = 1;
    }
    else
    {
        somaNaLista(ultimoMinerador, 50);
    }

    // ordem: quantidade, minerador, origem, destino, valor
    unsigned long quantidade = geraAleatorio(rand, 0, 61);

    bloco->data[183] = geraAleatorio(rand, 0, 255);
    ultimoMinerador = bloco->data[183];

    for (unsigned long t = 0; t < quantidade; t++)
    {
        unsigned long origem;
        unsigned long limite = 0;
        NoSaldo *noOrigem = NULL;

        if (tamanhoSaldo == 0)
        {
            // lista vazia: origem aleatoria e valor 0
            origem = geraAleatorio(rand, 0, 255);
        }
        else
        {
            // sorteia a posicao (1 ate o tamanho) e anda ate ela
            unsigned long pos = geraAleatorio(rand, 1, tamanhoSaldo);
            noOrigem = listaSaldo;
            for (unsigned long c = 1; c < pos; c++)
                noOrigem = noOrigem->proximo;

            origem = noOrigem->endereco;
            limite = noOrigem->saldo;
            if (limite > LIMITE_VALOR)
                limite = LIMITE_VALOR;
        }

        unsigned long destino = geraAleatorio(rand, 0, 255);
        unsigned long valor   = geraAleatorio(rand, 0, limite);

        bloco->data[t*3]     = origem;
        bloco->data[t*3 + 1] = destino;
        bloco->data[t*3 + 2] = valor;

        // sem origem na lista ou valor 0: a lista nao muda
        if (noOrigem == NULL || valor == 0)
            continue;

        // debita a origem e credita o destino
        noOrigem->saldo -= valor;
        somaNaLista(destino, valor);

        // se a origem zerou, remove da lista (por ultimo, para noOrigem continuar valido)
        if (noOrigem->saldo == 0)
        {
            NoSaldo **p = &listaSaldo;
            while (*p != noOrigem)
                p = &(*p)->proximo;
            *p = noOrigem->proximo;
            free(noOrigem);
            tamanhoSaldo--;
        }
    }
}

void liberaListaSaldo(void)
{
    NoSaldo *n = listaSaldo;
    while (n != NULL) {
        NoSaldo *prox = n->proximo;
        free(n);
        n = prox;
    }
    listaSaldo = NULL;
    tamanhoSaldo = 0;
    listaIniciada = 0;
}
//Funções Leonardo

//17
BlocoNaoMinerado alocaBlocoNaoMinerado(unsigned int numero, const unsigned char hashAnterior[SHA256_DIGEST_LENGTH]) {
    BlocoNaoMinerado bloco;
    int i;

    bloco.numero = numero;
    bloco.nonce = 0;

    for (i = 0; i < 184; i++)
        bloco.data[i] = 0;

    for (i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        if (hashAnterior != NULL)
            bloco.hashAnterior[i] = hashAnterior[i];
        else
            bloco.hashAnterior[i] = 0;
    }

    return bloco;
}

//18
BlocoMinerado* alocaBlocoMinerado(BlocoNaoMinerado bloco, const unsigned char hash[SHA256_DIGEST_LENGTH]) {
    BlocoMinerado *novo;
    int i;

    novo = malloc(sizeof(BlocoMinerado));
    if (novo == NULL)
        return NULL;

    novo->bloco = bloco;
    for (i = 0; i < SHA256_DIGEST_LENGTH; i++)
        novo->hash[i] = hash[i];
    novo->proximo = NULL;

    return novo;
}

//14
void insereBlocoBlockchain(BlocoMinerado **inicio, BlocoNaoMinerado bloco, unsigned char hash[SHA256_DIGEST_LENGTH]) {
    if (*inicio == NULL) {
        *inicio = alocaBlocoMinerado(bloco, hash);
        if (*inicio == NULL)
            printf("Erro: falha de alocacao no bloco %u\n", bloco.numero);
        return;
    }
    insereBlocoBlockchain(&((*inicio)->proximo), bloco, hash);
}

//15
void atualizaCarteira(unsigned int carteira[256], BlocoNaoMinerado *bloco) {
    int i;
    unsigned char origem, destino, valor, minerador;

    if (bloco->numero > 1) {
        for (i = 0; i < 61; i++) {    
            origem = bloco->data[3 * i];
            destino = bloco->data[3 * i + 1];
            valor = bloco->data[3 * i + 2];

            if (carteira[origem] >= valor) {
                carteira[origem] = carteira[origem] - valor;
                carteira[destino] = carteira[destino] + valor;
            } else {
                printf("Aviso: transacao %d do bloco %u ignorada (saldo insuficiente)\n", i + 1, bloco->numero);
            }
        }
    }

    minerador = bloco->data[183];                      
    carteira[minerador] = carteira[minerador] + 50;     
}

//16
//salvar em arquivo

void salvaArquivoBlockchain(BlocoMinerado *inicio, const char *nomeArquivo) {
    FILE *arq;
    BlocoMinerado *atual;
    int i;
    int total = 0;

    arq = fopen(nomeArquivo, "w");
    if (arq == NULL) {
        printf("Erro: nao foi possivel abrir o arquivo %s\n", nomeArquivo);
        return;
    }

    atual = inicio;
    while (atual != NULL) {
        fprintf(arq, "Bloco: %u\n", atual->bloco.numero);
        fprintf(arq, "Nonce: %u\n", atual->bloco.nonce);
        fprintf(arq, "Minerador: %u\n", atual->bloco.data[183]);

        fprintf(arq, "Hash anterior: ");
        for (i = 0; i < SHA256_DIGEST_LENGTH; i++)
            fprintf(arq, "%02x", atual->bloco.hashAnterior[i]);
        fprintf(arq, "\n");

        fprintf(arq, "Hash: ");
        for (i = 0; i < SHA256_DIGEST_LENGTH; i++)
            fprintf(arq, "%02x", atual->hash[i]);
        fprintf(arq, "\n");

        if (atual->bloco.numero == 1) {
            fprintf(arq, "Mensagem do genesis: ");
            for (i = 0; i < 183 && atual->bloco.data[i] != 0; i++)
                fprintf(arq, "%c", atual->bloco.data[i]);
            fprintf(arq, "\n");
        }

        fprintf(arq, "Data:");
        for (i = 0; i < 184; i++) {
            if (i % 16 == 0)
                fprintf(arq, "\n");
            fprintf(arq, " %3u", atual->bloco.data[i]);
        }
        fprintf(arq, "\n\n");

        total++;
        atual = atual->proximo;
    }

    fprintf(arq, "Total de blocos: %d\n", total);
    fclose(arq);
}
