struct TpCaixa{
	int valor;
	TpCaixa *ant, *prox;
};

void inicializar(TpCaixa *&conjunto){
	conjunto = NULL;
}

bool pertence(TpCaixa *conjunto, int aux){
	while(conjunto != NULL && conjunto->valor != aux){
		conjunto = conjunto->prox;
	}
	return conjunto != NULL;
}

//conjunto nao tem repetido, a ordem nao importa entao insere no inicio
void inserir(TpCaixa *&conjunto, int aux){
	TpCaixa *caixa;
	if(!pertence(conjunto, aux)){
		caixa = new TpCaixa;
		caixa->valor = aux;
		caixa->ant = NULL;
		caixa->prox = conjunto;
		if(conjunto != NULL){
			conjunto->ant = caixa;
		}
		conjunto = caixa;
	}
}

void uniao(TpCaixa *a, TpCaixa *b, TpCaixa *&c){
	inicializar(c);
	while(a != NULL){
		inserir(c, a->valor);
		a = a->prox;
	}
	while(b != NULL){
		inserir(c, b->valor);
		b = b->prox;
	}
}

void intersecao(TpCaixa *a, TpCaixa *b, TpCaixa *&c){
	inicializar(c);
	while(a != NULL){
		if(pertence(b, a->valor)){
			inserir(c, a->valor);
		}
		a = a->prox;
	}
}

//o que esta no a e nao esta no b
void diferenca(TpCaixa *a, TpCaixa *b, TpCaixa *&c){
	inicializar(c);
	while(a != NULL){
		if(!pertence(b, a->valor)){
			inserir(c, a->valor);
		}
		a = a->prox;
	}
}

void exibir(TpCaixa *conjunto){
	printf("{ ");
	while(conjunto != NULL){
		printf("%d ", conjunto->valor);
		conjunto = conjunto->prox;
	}
	printf("}\n");
}

void esvaziar(TpCaixa *&conjunto){
	TpCaixa *temp;
	while(conjunto != NULL){
		temp = conjunto;
		conjunto = conjunto->prox;
		delete(temp);
	}
}
