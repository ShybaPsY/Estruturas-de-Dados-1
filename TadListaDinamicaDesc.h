
struct TpCaixa{
	TpCaixa *prox;
	int valor;
};

struct TpDesc{
	TpCaixa *inicio,*fim;
};

void inicializar(TpDesc &d){
	d.inicio = NULL;
	d.fim = NULL;
}

TpCaixa *novaCaixa(int aux){
	TpCaixa *caixa = new TpCaixa;
	caixa->prox = NULL;
	caixa->valor = aux;
	return caixa;
}

void inserir(TpDesc &d, int aux){
	
	TpCaixa *caixa = novaCaixa(aux);
	
	if(d.inicio == NULL){
		d.inicio = d.fim = caixa;
	}
	else{
		d.fim->prox = caixa;
		d.fim=caixa;
	}
}


void excluir(TpDesc &d, int aux){
	
	TpCaixa *atual;
	
	if(d.inicio == NULL){
		printf("Lista Vazia\n");
	}
	else{
		if(d.inicio->valor == aux){
			atual = d.inicio;
			d.inicio=atual->prox;
			if(d.inicio == NULL){
				d.fim = NULL;
			}
			delete(atual);
			printf("Valor excluido\n");
		}
		else{
			atual=d.inicio;
			while(atual->prox != NULL && atual->prox->valor!=aux){
				atual=atual->prox;
			}
			if(atual->prox == NULL){
				printf("Valor nao existe\n");
			}
			else{
				if(atual->prox == d.fim){
					d.fim = atual;
				}
				TpCaixa *temp=atual->prox;
				atual->prox=temp->prox;
				delete(temp);
				printf("Valor excluido\n");
			}
		}
	}
}

TpCaixa *buscaExaustiva(TpDesc &d, int aux){
	
	TpCaixa *atual = d.inicio;
	
	while(atual != NULL && atual->valor != aux){
		atual = atual->prox;
	}
	return atual;
}

void alterar(TpDesc &d, int aux, int valor){
	
	TpCaixa *atual;
	
	if(d.inicio == NULL){
		printf("Lista Vazia\n");
	}
	else{
		atual = buscaExaustiva(d, aux);
		if(atual == NULL){
			printf("Valor nao existe\n");
		}
		else{
			atual->valor = valor;
			printf("Valor alterado\n");
		}
	}
}

void exibir(TpDesc &d){
	
	TpCaixa *atual;
	
	if(d.inicio==NULL){
		printf("Lista Vazia\n");
	}
	else{
		atual=d.inicio;
		while(atual!=NULL){
			printf("Valor: %d\n",atual->valor);
			atual = atual->prox;
		}
	}
}

void exibirInvertido(TpCaixa *c){
	
	if(c!=NULL){
		exibirInvertido(c->prox);
		printf("Valor: %d\n",c->valor);
	}
}

