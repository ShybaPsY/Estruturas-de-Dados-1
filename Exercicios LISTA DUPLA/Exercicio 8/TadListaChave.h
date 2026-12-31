//lista dupla ordenada pela chave

struct TpCaixa{
	int chave;
	char nome[20];
	TpCaixa *ant, *prox;
};

void inicializar(TpCaixa *&lista){
	lista = NULL;
}

TpCaixa *novaCaixa(int chave, const char nome[20]){
	TpCaixa *caixa = new TpCaixa;
	caixa->chave = chave;
	strcpy(caixa->nome, nome);
	caixa->ant = caixa->prox = NULL;
	return caixa;
}

//a) para quando passar da chave, porque esta ordenada
TpCaixa *busca(TpCaixa *lista, int chave){
	while(lista != NULL && lista->chave < chave){
		lista = lista->prox;
	}
	if(lista != NULL && lista->chave == chave){
		return lista;
	}
	else{
		return NULL;
	}
}

//b) nao aceita chave repetida
bool inserir(TpCaixa *&lista, int chave, const char nome[20]){
	TpCaixa *caixa, *atual;
	if(busca(lista, chave) != NULL){
		return false;
	}
	else{
		caixa = novaCaixa(chave, nome);
		if(lista == NULL || chave < lista->chave){
			caixa->prox = lista;
			if(lista != NULL){
				lista->ant = caixa;
			}
			lista = caixa;
		}
		else{
			atual = lista;
			while(atual->prox != NULL && atual->prox->chave < chave){
				atual = atual->prox;
			}
			caixa->ant = atual;
			caixa->prox = atual->prox;
			if(atual->prox != NULL){
				atual->prox->ant = caixa;
			}
			atual->prox = caixa;
		}
		return true;
	}
}

//c)
bool excluir(TpCaixa *&lista, int chave){
	TpCaixa *temp = busca(lista, chave);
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

//d)
void exibir(TpCaixa *lista){
	while(lista != NULL){
		printf("%d-%s ", lista->chave, lista->nome);
		lista = lista->prox;
	}
	printf("\n");
}

//e)
void copiar(TpCaixa *l1, TpCaixa *&l2){
	TpCaixa *fim=NULL, *caixa;
	l2 = NULL;
	while(l1 != NULL){
		caixa = novaCaixa(l1->chave, l1->nome);
		caixa->ant = fim;
		if(fim == NULL){
			l2 = caixa;
		}
		else{
			fim->prox = caixa;
		}
		fim = caixa;
		l1 = l1->prox;
	}
}

//f) liga a l2 no fim da l1, so continua em ordem se as chaves da l2 forem maiores
void concatenar(TpCaixa *&l1, TpCaixa *&l2){
	TpCaixa *atual;
	if(l1 == NULL){
		l1 = l2;
	}
	else{
		if(l2 != NULL){
			atual = l1;
			while(atual->prox != NULL){
				atual = atual->prox;
			}
			atual->prox = l2;
			l2->ant = atual;
		}
	}
	l2 = NULL;
}

//g) junta as duas em ordem, l1 e l2 terminam vazias
void intercalar(TpCaixa *&l1, TpCaixa *&l2, TpCaixa *&l3){
	TpCaixa *fim=NULL, *caixa;
	l3 = NULL;
	while(l1 != NULL || l2 != NULL){
		if(l2 == NULL || (l1 != NULL && l1->chave <= l2->chave)){
			caixa = l1;
			l1 = l1->prox;
		}
		else{
			caixa = l2;
			l2 = l2->prox;
		}
		caixa->ant = fim;
		caixa->prox = NULL;
		if(fim == NULL){
			l3 = caixa;
		}
		else{
			fim->prox = caixa;
		}
		fim = caixa;
	}
}

void esvaziar(TpCaixa *&lista){
	TpCaixa *temp;
	while(lista != NULL){
		temp = lista;
		lista = lista->prox;
		delete(temp);
	}
}
