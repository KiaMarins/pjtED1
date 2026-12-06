//Funcoes feitas

//ROLLBACK
#define MAX_TRANS 61
#define POS_MINERADOR 183
#define RECOMPENSA 50
static int contaTransacoes(const BlocoNaoMinerado *b);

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
    aux[b->bloco.data[183]] -= 50;
  }

  //mostra a cópia da carteira
  for(int i = 0; i < 256; i++)
    printf("carteira[%d] = %u\n", i, aux[i]);
}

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


//copiaOrdenaImprimeNonce
#define MAX_TRANS 61
#define POS_MINERADOR 183
#define RECOMPENSA 50

static int  contaTransacoes(const BlocoNaoMinerado *b);
static void imprimeHash(const unsigned char *h);
static void imprimeBlocoCompleto(const BlocoMinerado *b);
static int  comparaNonce(const void *a, const void *b);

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
    imprimeBlocoCompleto(&vetor[i]);                       //imprimir o vetor

  free(vetor);
}

static int comparaNonce(const void *a, const void *b){ 
  unsigned int x = ((const BlocoMinerado *)a)->bloco.nonce;         //comparação dos nonces
  unsigned int y = ((const BlocoMinerado *)b)->bloco.nonce;
  return (x > y) - (x < y);
}

//imprime um hash em hexadecimal (32 bytes = 64 caracteres)
static void imprimeHash(const unsigned char *h){
  for(int i = 0; i < SHA256_DIGEST_LENGTH; i++)
    printf("%02x", h[i]);  //imprime um byte do hash
  printf("\n");
}

//imprime todos os dados de um bloco minerado
static void imprimeBlocoCompleto(const BlocoMinerado *b){
  printf("Bloco: %u\n", b->bloco.numero);
  printf("Nonce: %u\n", b->bloco.nonce);

  if(b->bloco.numero == 1){
    printf("Data: %.183s\n", (const char *)b->bloco.data);  //imprime no máximo 183 caracteres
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


//Desaloca Blockchain
#define MAX_TRANS 61
#define POS_MINERADOR 183
#define RECOMPENSA 50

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


//Desaloca bloco não minerado
#define MAX_TRANS 61
#define POS_MINERADOR 183
#define RECOMPENSA 50

void desalocaBlocoNaoMinerado(BlocoNaoMinerado **aux){
  if(aux != NULL && *aux != NULL){   //confere se há algo para liberar
    free(*aux);                      //libera o bloco
    *aux = NULL;                     //evita ponteiro pendurado na main
  }
}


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
