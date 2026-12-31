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
	caixa->ant = caixa->prox = NULL;
	return caixa;
}

void inserir(TpCaixa *&lista, const char nome[20]){
	TpCaixa *caixa = novaCaixa(nome), *atual;
	if(lista == NULL){
		lista = caixa;
	}
	else{
		if(stricmp(nome, lista->nome) <= 0){
			caixa->prox = lista;
			lista->ant = caixa;
			lista = caixa;
		}
		else{
			atual = lista;
			while(atual->prox != NULL && stricmp(nome, atual->prox->nome) > 0){
				atual = atual->prox;
			}
			caixa->prox = atual->prox;
			caixa->ant = atual;
			if(atual->prox != NULL){
				atual->prox->ant = caixa;
			}
			atual->prox = caixa;
		}
	}
}

//como esta ordenada, da para parar quando passar do nome
TpCaixa *busca(TpCaixa *lista, const char nome[20]){
	while(lista != NULL && stricmp(nome, lista->nome) > 0){
		lista = lista->prox;
	}
	if(lista != NULL && stricmp(nome, lista->nome) == 0){
		return lista;
	}
	else{
		return NULL;
	}
}

bool excluir(TpCaixa *&lista, const char nome[20]){
	TpCaixa *temp = busca(lista, nome);
	if(temp == NULL){
		return false;
	}
	else{
		if(temp->ant == NULL){
			lista = temp->prox;
		}
		else{
			temp->ant->prox = temp->prox;
		}
		if(temp->prox != NULL){
			temp->prox->ant = temp->ant;
		}
		delete(temp);
		return true;
	}
}

void exibir(TpCaixa *lista){
	while(lista != NULL){
		printf("%s ", lista->nome);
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
