struct TpCaixa{
	char nome[20];
	TpCaixa *prox;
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
	caixa->prox = NULL;
	return caixa;
}

void inserir(TpCaixa *&inicio, TpCaixa *&fim, const char nome[20]){
	TpCaixa *caixa = novaCaixa(nome);
	if(inicio == NULL){
		inicio = fim = caixa;
	}
	else{
		fim->prox = caixa;
		fim = caixa;
	}
}

void retirar(TpCaixa *&inicio, TpCaixa *&fim, char nome[20]){
	TpCaixa *temp = inicio;
	strcpy(nome, temp->nome);
	inicio = temp->prox;
	if(inicio == NULL){ //era o ultimo
		fim = NULL;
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

void esvaziar(TpCaixa *&inicio, TpCaixa *&fim){
	char nome[20];
	while(!filaVazia(inicio)){
		retirar(inicio, fim, nome);
	}
}
