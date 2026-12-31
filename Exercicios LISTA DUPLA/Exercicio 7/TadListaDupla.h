struct TpCaixa{
	char comando[50];
	TpCaixa *ant, *prox;
};

void inicializar(TpCaixa *&lista){
	lista = NULL;
}

TpCaixa *ultimaCaixa(TpCaixa *lista){
	while(lista->prox != NULL){
		lista = lista->prox;
	}
	return lista;
}

void inserirFim(TpCaixa *&lista, char comando[50]){
	TpCaixa *caixa = new TpCaixa, *ultimo;
	strcpy(caixa->comando, comando);
	caixa->ant = caixa->prox = NULL;
	if(lista == NULL){
		lista = caixa;
	}
	else{
		ultimo = ultimaCaixa(lista);
		ultimo->prox = caixa;
		caixa->ant = ultimo;
	}
}

//o ultimo vira o primeiro
void rotacionarDireita(TpCaixa *&lista){
	TpCaixa *ultimo = ultimaCaixa(lista);
	ultimo->ant->prox = NULL;
	ultimo->ant = NULL;
	ultimo->prox = lista;
	lista->ant = ultimo;
	lista = ultimo;
}

//o primeiro vira o ultimo
void rotacionarEsquerda(TpCaixa *&lista){
	TpCaixa *primeiro = lista, *ultimo = ultimaCaixa(lista);
	lista = primeiro->prox;
	lista->ant = NULL;
	primeiro->prox = NULL;
	primeiro->ant = ultimo;
	ultimo->prox = primeiro;
}

//n positivo = direita, n negativo = esquerda
void rotacionar(TpCaixa *&lista, int n){
	if(lista != NULL && lista->prox != NULL){
		while(n > 0){
			rotacionarDireita(lista);
			n--;
		}
		while(n < 0){
			rotacionarEsquerda(lista);
			n++;
		}
	}
}

void exibir(TpCaixa *lista){
	while(lista != NULL){
		printf("[%s] ", lista->comando);
		lista = lista->prox;
	}
	printf("\n");
}

void esvaziar(TpCaixa *&lista){
	TpCaixa *temp;
	while(lista != NULL){
		temp = lista;
		lista = lista->prox;
		delete(temp);
	}
}
