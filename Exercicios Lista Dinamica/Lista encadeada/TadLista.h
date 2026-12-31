struct TpCaixa{
	char nome[20];
	TpCaixa *prox;
};

void inicializar(TpCaixa *&lista){
	lista = NULL;
}

TpCaixa *novaCaixa(char nome[20]){
	TpCaixa *caixa = new TpCaixa;
	strcpy(caixa->nome, nome);
	caixa->prox = NULL;
	return caixa;
}

//a)
void exibirPrimeiro(TpCaixa *lista){
	if(lista == NULL){
		printf("Lista vazia\n");
	}
	else{
		printf("Primeiro: %s\n", lista->nome);
	}
}

//b)
void exibirUltimo(TpCaixa *lista){
	if(lista == NULL){
		printf("Lista vazia\n");
	}
	else{
		while(lista->prox != NULL){
			lista = lista->prox;
		}
		printf("Ultimo: %s\n", lista->nome);
	}
}

//c)
void inserirFim(TpCaixa *&lista, char nome[20]){
	TpCaixa *atual;
	if(lista == NULL){
		lista = novaCaixa(nome);
	}
	else{
		atual = lista;
		while(atual->prox != NULL){
			atual = atual->prox;
		}
		atual->prox = novaCaixa(nome);
	}
}

//e)
TpCaixa *buscaExaustiva(TpCaixa *lista, char nome[20]){
	while(lista != NULL && stricmp(lista->nome, nome) != 0){
		lista = lista->prox;
	}
	return lista;
}

//d) os dois precisam existir e estar um do lado do outro
bool inserirEntre(TpCaixa *lista, char nome1[20], char nome2[20], char nome[20]){
	TpCaixa *atual = buscaExaustiva(lista, nome1), *caixa;
	if(atual == NULL || atual->prox == NULL || stricmp(atual->prox->nome, nome2) != 0){
		return false;
	}
	else{
		caixa = novaCaixa(nome);
		caixa->prox = atual->prox;
		atual->prox = caixa;
		return true;
	}
}

//f)
void exibirRecursivo(TpCaixa *lista){
	if(lista != NULL){
		printf("%s ", lista->nome);
		exibirRecursivo(lista->prox);
	}
}

//g)
bool excluir(TpCaixa *&lista, char nome[20]){
	TpCaixa *atual, *temp;
	if(lista == NULL){
		return false;
	}
	else{
		if(stricmp(lista->nome, nome) == 0){
			temp = lista;
			lista = lista->prox;
			delete(temp);
			return true;
		}
		else{
			atual = lista;
			while(atual->prox != NULL && stricmp(atual->prox->nome, nome) != 0){
				atual = atual->prox;
			}
			if(atual->prox == NULL){
				return false;
			}
			else{
				temp = atual->prox;
				atual->prox = temp->prox;
				delete(temp);
				return true;
			}
		}
	}
}

//h)
void excluirTodos(TpCaixa *&lista){
	TpCaixa *temp;
	while(lista != NULL){
		temp = lista;
		lista = lista->prox;
		delete(temp);
	}
}

void excluirTodosRecursivo(TpCaixa *&lista){
	if(lista != NULL){
		excluirTodosRecursivo(lista->prox);
		delete(lista);
		lista = NULL;
	}
}

//i)
void inserirOrdenado(TpCaixa *&lista, char nome[20]){
	TpCaixa *caixa = novaCaixa(nome), *atual;
	if(lista == NULL || stricmp(nome, lista->nome) <= 0){
		caixa->prox = lista;
		lista = caixa;
	}
	else{
		atual = lista;
		while(atual->prox != NULL && stricmp(nome, atual->prox->nome) > 0){
			atual = atual->prox;
		}
		caixa->prox = atual->prox;
		atual->prox = caixa;
	}
}
