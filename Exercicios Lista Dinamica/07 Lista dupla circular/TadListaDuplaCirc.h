//ordenada, o ant do primeiro e o ultimo e o prox do ultimo e o primeiro

struct TpCaixa{
	char nome[20];
	TpCaixa *ant, *prox;
};

void inicializar(TpCaixa *&lista){
	lista = NULL;
}

TpCaixa *novaCaixa(const char nome[20]){
	TpCaixa *caixa = new TpCaixa;
	strcpy(caixa->nome, nome);
	caixa->ant = caixa->prox = caixa;
	return caixa;
}

//coloca a caixa antes da atual
void ligarAntes(TpCaixa *atual, TpCaixa *caixa){
	caixa->prox = atual;
	caixa->ant = atual->ant;
	atual->ant->prox = caixa;
	atual->ant = caixa;
}

void inserir(TpCaixa *&lista, const char nome[20]){
	TpCaixa *caixa = novaCaixa(nome), *atual;
	if(lista == NULL){
		lista = caixa;
	}
	else{
		if(stricmp(nome, lista->nome) <= 0){
			ligarAntes(lista, caixa);
			lista = caixa;
		}
		else{
			atual = lista->prox;
			while(atual != lista && stricmp(nome, atual->nome) > 0){
				atual = atual->prox;
			}
			//se deu a volta inteira, antes do primeiro e o mesmo que no fim
			ligarAntes(atual, caixa);
		}
	}
}

bool excluir(TpCaixa *&lista, const char nome[20]){
	TpCaixa *atual = lista;
	if(lista == NULL){
		return false;
	}
	else{
		while(atual->prox != lista && stricmp(atual->nome, nome) != 0){
			atual = atual->prox;
		}
		if(stricmp(atual->nome, nome) != 0){
			return false;
		}
		else{
			if(atual->prox == atual){
				lista = NULL;
			}
			else{
				atual->ant->prox = atual->prox;
				atual->prox->ant = atual->ant;
				if(atual == lista){
					lista = atual->prox;
				}
			}
			delete(atual);
			return true;
		}
	}
}

void exibir(TpCaixa *lista){
	TpCaixa *atual = lista;
	if(lista == NULL){
		printf("Lista vazia");
	}
	else{
		do{
			printf("%s ", atual->nome);
			atual = atual->prox;
		}while(atual != lista);
	}
	printf("\n");
}

void exibirInvertido(TpCaixa *lista){
	TpCaixa *atual;
	if(lista == NULL){
		printf("Lista vazia");
	}
	else{
		atual = lista->ant;
		do{
			printf("%s ", atual->nome);
			atual = atual->ant;
		}while(atual != lista->ant);
	}
	printf("\n");
}

void esvaziar(TpCaixa *&lista){
	while(lista != NULL){
		excluir(lista, lista->nome);
	}
}
