//o ultimo aponta para o primeiro, entao nunca tem NULL no meio do caminho

struct TpCaixa{
	char nome[20];
	TpCaixa *prox;
};

void inicializar(TpCaixa *&lista){
	lista = NULL;
}

TpCaixa *novaCaixa(const char nome[20]){
	TpCaixa *caixa = new TpCaixa;
	strcpy(caixa->nome, nome);
	caixa->prox = caixa;
	return caixa;
}

TpCaixa *ultimaCaixa(TpCaixa *lista){
	TpCaixa *atual = lista;
	while(atual->prox != lista){
		atual = atual->prox;
	}
	return atual;
}

void inserir(TpCaixa *&lista, const char nome[20]){
	TpCaixa *caixa = novaCaixa(nome), *ultimo;
	if(lista == NULL){
		lista = caixa;
	}
	else{
		ultimo = ultimaCaixa(lista);
		ultimo->prox = caixa;
		caixa->prox = lista;
	}
}

TpCaixa *buscaExaustiva(TpCaixa *lista, const char nome[20]){
	TpCaixa *atual = lista;
	if(lista == NULL){
		return NULL;
	}
	else{
		while(atual->prox != lista && strcmp(atual->nome, nome) != 0){
			atual = atual->prox;
		}
		if(strcmp(atual->nome, nome) == 0){
			return atual;
		}
		else{
			return NULL;
		}
	}
}

bool excluir(TpCaixa *&lista, const char nome[20]){
	TpCaixa *temp = buscaExaustiva(lista, nome), *anterior;
	if(temp == NULL){
		return false;
	}
	else{
		if(temp->prox == temp){ //so tinha ele
			lista = NULL;
		}
		else{
			anterior = temp;
			while(anterior->prox != temp){
				anterior = anterior->prox;
			}
			anterior->prox = temp->prox;
			if(temp == lista){
				lista = temp->prox;
			}
		}
		delete(temp);
		return true;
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

void esvaziar(TpCaixa *&lista){
	while(lista != NULL){
		excluir(lista, lista->nome);
	}
}
