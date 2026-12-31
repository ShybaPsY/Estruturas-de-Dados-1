struct TpCaixa{
	int valor;
	TpCaixa *prox;
};

void inicializar(TpCaixa *&topo){
	topo = NULL;
}

bool pilhaVazia(TpCaixa *topo){
	return topo == NULL;
}

TpCaixa *novaCaixa(int aux){
	TpCaixa *caixa = new TpCaixa;
	caixa->valor = aux;
	caixa->prox = NULL;
	return caixa;
}

void inserir(TpCaixa *&topo, int aux){
	TpCaixa *caixa = novaCaixa(aux);
	caixa->prox = topo;
	topo = caixa;
}

int retirar(TpCaixa *&topo){
	TpCaixa *temp = topo;
	int aux = temp->valor;
	topo = temp->prox;
	delete(temp);
	return aux;
}

int ultimoValor(TpCaixa *topo){
	return topo->valor;
}

void exibir(TpCaixa *topo){
	while(topo != NULL){
		printf("%d ", topo->valor);
		topo = topo->prox;
	}
	printf("\n");
}

void esvaziar(TpCaixa *&topo){
	while(!pilhaVazia(topo)){
		retirar(topo);
	}
}
