//Funcoes feitas

//ROLLBACK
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
