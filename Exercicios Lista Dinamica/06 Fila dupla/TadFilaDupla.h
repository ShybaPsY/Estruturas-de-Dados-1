struct TpCaixa{
	char nome[20];
	TpCaixa *ant, *prox;
};

void inicializar(TpCaixa *&inicio, TpCaixa *&fim){
	inicio = fim = NULL;
}

bool filaVazia(TpCaixa *inicio){
	return inicio == NULL;
}

TpCaixa *novaCaixa(const char nome[20]){
	TpCaixa *caixa = new TpCaixa;
	strcpy(caixa->nome, nome);
	caixa->ant = caixa->prox = NULL;
	return caixa;
}

void inserir(TpCaixa *&inicio, TpCaixa *&fim, const char nome[20]){
	TpCaixa *caixa = novaCaixa(nome);
	if(inicio == NULL){
		inicio = fim = caixa;
	}
	else{
		caixa->ant = fim;
		fim->prox = caixa;
		fim = caixa;
	}
}

void retirar(TpCaixa *&inicio, TpCaixa *&fim, char nome[20]){
	TpCaixa *temp = inicio;
	strcpy(nome, temp->nome);
	inicio = temp->prox;
	if(inicio == NULL){
		fim = NULL;
	}
	else{
		inicio->ant = NULL;
	}
	delete(temp);
}

void exibir(TpCaixa *inicio){
	while(inicio != NULL){
		printf("%s ", inicio->nome);
		inicio = inicio->prox;
	}
	printf("\n");
}

void exibirInvertido(TpCaixa *fim){
	while(fim != NULL){
		printf("%s ", fim->nome);
		fim = fim->ant;
	}
	printf("\n");
}
