//dupla e circular, a prioridade 1 e a maior

struct TpCaixa{
	char nome[20];
	int prioridade;
	TpCaixa *ant, *prox;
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

TpCaixa *novaCaixa(const char nome[20], int prioridade){
	TpCaixa *caixa = new TpCaixa;
	strcpy(caixa->nome, nome);
	caixa->prioridade = prioridade;
	caixa->ant = caixa->prox = caixa;
	return caixa;
}

void inserir(TpDesc &d, const char nome[20], int prioridade){
	TpCaixa *caixa = novaCaixa(nome, prioridade), *atual;
	if(d.inicio == NULL){
		d.inicio = d.fim = caixa;
	}
	else{
		atual = d.fim;
		while(atual != d.inicio && atual->prioridade > prioridade){
			atual = atual->ant;
		}
		if(atual->prioridade > prioridade){ //passou na frente de todos
			atual = d.fim;
			d.inicio = caixa;
		}
		else{
			if(atual == d.fim){
				d.fim = caixa;
			}
		}
		caixa->ant = atual;
		caixa->prox = atual->prox;
		atual->prox->ant = caixa;
		atual->prox = caixa;
	}
	d.qtde++;
}

void retirar(TpDesc &d, char nome[20], int &prioridade){
	TpCaixa *temp = d.inicio;
	strcpy(nome, temp->nome);
	prioridade = temp->prioridade;
	if(d.qtde == 1){
		d.inicio = d.fim = NULL;
	}
	else{
		d.inicio = temp->prox;
		d.inicio->ant = d.fim;
		d.fim->prox = d.inicio;
	}
	delete(temp);
	d.qtde--;
}

//com a qtde nao precisa comparar com o inicio para saber se deu a volta
void exibir(TpDesc d){
	int i;
	printf("(%d) ", d.qtde);
	for(i=0; i<d.qtde; i++){
		printf("[%s %d] ", d.inicio->nome, d.inicio->prioridade);
		d.inicio = d.inicio->prox;
	}
	printf("\n");
}
