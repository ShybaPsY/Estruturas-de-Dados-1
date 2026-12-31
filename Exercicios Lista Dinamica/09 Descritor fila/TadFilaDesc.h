struct TpCaixa{
	char nome[20];
	TpCaixa *prox;
};

struct TpDesc{
	TpCaixa *inicio, *fim;
	int qtde;
};

void inicializar(TpDesc &d){
	d.inicio = d.fim = NULL;
	d.qtde = 0;
}

bool filaVazia(int qtde){
	return qtde == 0;
}

TpCaixa *novaCaixa(const char nome[20]){
	TpCaixa *caixa = new TpCaixa;
	strcpy(caixa->nome, nome);
	caixa->prox = NULL;
	return caixa;
}

void inserir(TpDesc &d, const char nome[20]){
	TpCaixa *caixa = novaCaixa(nome);
	if(d.inicio == NULL){
		d.inicio = d.fim = caixa;
	}
	else{
		d.fim->prox = caixa;
		d.fim = caixa;
	}
	d.qtde++;
}

void retirar(TpDesc &d, char nome[20]){
	TpCaixa *temp = d.inicio;
	strcpy(nome, temp->nome);
	d.inicio = temp->prox;
	if(d.inicio == NULL){
		d.fim = NULL;
	}
	d.qtde--;
	delete(temp);
}

void exibir(TpDesc d){
	printf("(%d) ", d.qtde);
	while(d.inicio != NULL){
		printf("%s ", d.inicio->nome);
		d.inicio = d.inicio->prox;
	}
	printf("\n");
}
