//a prioridade 1 e a maior

struct TpCaixa{
	char nome[20];
	int prioridade;
	TpCaixa *ant, *prox;
};

void inicializar(TpCaixa *&inicio, TpCaixa *&fim){
	inicio = fim = NULL;
}

bool filaVazia(TpCaixa *inicio){
	return inicio == NULL;
}

TpCaixa *novaCaixa(const char nome[20], int prioridade){
	TpCaixa *caixa = new TpCaixa;
	strcpy(caixa->nome, nome);
	caixa->prioridade = prioridade;
	caixa->ant = caixa->prox = caixa;
	return caixa;
}

void inserir(TpCaixa *&inicio, TpCaixa *&fim, const char nome[20], int prioridade){
	TpCaixa *caixa = novaCaixa(nome, prioridade), *atual;
	if(inicio == NULL){
		inicio = fim = caixa;
	}
	else{
		//procura de tras para frente quem fica antes dela
		atual = fim;
		while(atual != inicio && atual->prioridade > prioridade){
			atual = atual->ant;
		}
		if(atual->prioridade > prioridade){ //passou na frente de todos
			atual = fim;
			inicio = caixa;
		}
		else{
			if(atual == fim){
				fim = caixa;
			}
		}
		caixa->ant = atual;
		caixa->prox = atual->prox;
		atual->prox->ant = caixa;
		atual->prox = caixa;
	}
}

void retirar(TpCaixa *&inicio, TpCaixa *&fim, char nome[20], int &prioridade){
	TpCaixa *temp = inicio;
	strcpy(nome, temp->nome);
	prioridade = temp->prioridade;
	if(inicio == fim){
		inicio = fim = NULL;
	}
	else{
		inicio = temp->prox;
		inicio->ant = fim;
		fim->prox = inicio;
	}
	delete(temp);
}

void exibir(TpCaixa *inicio){
	TpCaixa *atual = inicio;
	if(inicio == NULL){
		printf("Fila vazia");
	}
	else{
		do{
			printf("[%s %d] ", atual->nome, atual->prioridade);
			atual = atual->prox;
		}while(atual != inicio);
	}
	printf("\n");
}
