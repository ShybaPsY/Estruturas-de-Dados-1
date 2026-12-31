//o no head nao guarda elemento, o prox dele e o primeiro e o ant e o ultimo
//com a lista vazia ele aponta para ele mesmo, entao nunca precisa testar NULL

struct TpCaixa{
	int valor;
	TpCaixa *ant, *prox;
};

void inicializar(TpCaixa *&head){
	head = new TpCaixa;
	head->ant = head->prox = head;
}

bool listaVazia(TpCaixa *head){
	return head->prox == head;
}

TpCaixa *busca(TpCaixa *head, int aux){
	TpCaixa *atual = head->prox;
	while(atual != head && atual->valor != aux){
		atual = atual->prox;
	}
	if(atual == head){
		return NULL;
	}
	else{
		return atual;
	}
}

//insere no fim, que e antes do head
void inserir(TpCaixa *head, int aux){
	TpCaixa *caixa = new TpCaixa;
	caixa->valor = aux;
	caixa->prox = head;
	caixa->ant = head->ant;
	head->ant->prox = caixa;
	head->ant = caixa;
}

bool excluir(TpCaixa *head, int aux){
	TpCaixa *temp = busca(head, aux);
	if(temp == NULL){
		return false;
	}
	else{
		temp->ant->prox = temp->prox;
		temp->prox->ant = temp->ant;
		delete(temp);
		return true;
	}
}

void exibir(TpCaixa *head){
	TpCaixa *atual = head->prox;
	while(atual != head){
		printf("%d ", atual->valor);
		atual = atual->prox;
	}
	printf("\n");
}

void exibirInvertido(TpCaixa *head){
	TpCaixa *atual = head->ant;
	while(atual != head){
		printf("%d ", atual->valor);
		atual = atual->ant;
	}
	printf("\n");
}

//apaga tudo, inclusive o head
void esvaziar(TpCaixa *&head){
	while(!listaVazia(head)){
		excluir(head, head->prox->valor);
	}
	delete(head);
	head = NULL;
}
