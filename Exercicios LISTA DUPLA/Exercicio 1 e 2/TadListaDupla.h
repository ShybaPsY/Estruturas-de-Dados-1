struct TpCaixa{
	char info[20];
	TpCaixa *ant, *prox;
};

void inicializar(TpCaixa *&lista){
	lista = NULL;
}

TpCaixa *novaCaixa(char info[20]){
	TpCaixa *caixa = new TpCaixa;
	strcpy(caixa->info, info);
	caixa->ant = caixa->prox = NULL;
	return caixa;
}

//Exercicio 1
void inserirOrdenado(TpCaixa *&lista, char info[20]){
	TpCaixa *caixa = novaCaixa(info), *atual;
	if(lista == NULL){
		lista = caixa;
	}
	else{
		if(stricmp(info, lista->info) <= 0){
			caixa->prox = lista;
			lista->ant = caixa;
			lista = caixa;
		}
		else{
			atual = lista;
			while(atual->prox != NULL && stricmp(info, atual->prox->info) > 0){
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

bool excluir(TpCaixa *&lista, char info[20]){
	TpCaixa *atual = lista;
	while(atual != NULL && stricmp(atual->info, info) != 0){
		atual = atual->prox;
	}
	if(atual == NULL){
		return false;
	}
	else{
		if(atual->ant == NULL){
			lista = atual->prox;
		}
		else{
			atual->ant->prox = atual->prox;
		}
		if(atual->prox != NULL){
			atual->prox->ant = atual->ant;
		}
		delete(atual);
		return true;
	}
}

//Exercicio 2
void exibirCrescente(TpCaixa *lista){
	while(lista != NULL){
		printf("%s ", lista->info);
		lista = lista->prox;
	}
	printf("\n");
}

//vai ate o ultimo e volta pelo ant
void exibirDecrescente(TpCaixa *lista){
	if(lista != NULL){
		while(lista->prox != NULL){
			lista = lista->prox;
		}
		while(lista != NULL){
			printf("%s ", lista->info);
			lista = lista->ant;
		}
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
