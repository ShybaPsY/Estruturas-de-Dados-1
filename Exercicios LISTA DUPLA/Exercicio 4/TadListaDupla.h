#define MAXK 10

struct TpCaixa{
	int valor;
	TpCaixa *ant, *prox;
};

void inicializar(TpCaixa *&lista){
	lista = NULL;
}

TpCaixa *novaCaixa(int aux){
	TpCaixa *caixa = new TpCaixa;
	caixa->valor = aux;
	caixa->ant = caixa->prox = NULL;
	return caixa;
}

void inserirFim(TpCaixa *&lista, int aux){
	TpCaixa *caixa = novaCaixa(aux), *atual;
	if(lista == NULL){
		lista = caixa;
	}
	else{
		atual = lista;
		while(atual->prox != NULL){
			atual = atual->prox;
		}
		atual->prox = caixa;
		caixa->ant = atual;
	}
}

int contar(TpCaixa *lista){
	int cont=0;
	while(lista != NULL){
		cont++;
		lista = lista->prox;
	}
	return cont;
}

//a)
TpCaixa *buscaExaustiva(TpCaixa *lista, int aux){
	while(lista != NULL && lista->valor != aux){
		lista = lista->prox;
	}
	return lista;
}

//b) as caixas das duas passam para a l3, por isso l1 e l2 terminam vazias
void intercalar(TpCaixa *&l1, TpCaixa *&l2, TpCaixa *&l3){
	TpCaixa *fim=NULL, *caixa;
	l3 = NULL;
	while(l1 != NULL || l2 != NULL){
		if(l2 == NULL || (l1 != NULL && l1->valor <= l2->valor)){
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

//c) corta em k partes, se nao der exato as primeiras ficam com um a mais
void dividir(TpCaixa *&lista, TpCaixa *vet[MAXK], int k){
	int i, j, qtde, tam, resto;
	TpCaixa *atual;
	qtde = contar(lista);
	tam = qtde/k;
	resto = qtde%k;
	for(i=0; i<k; i++){
		vet[i] = lista;
		j = tam;
		if(i < resto){
			j++;
		}
		if(j == 0){
			vet[i] = NULL;
		}
		else{
			atual = lista;
			while(j > 1){
				atual = atual->prox;
				j--;
			}
			lista = atual->prox;
			atual->prox = NULL;
			if(lista != NULL){
				lista->ant = NULL;
			}
		}
	}
}

//d)
void copiar(TpCaixa *lista, TpCaixa *&copia){
	TpCaixa *fim=NULL, *caixa;
	copia = NULL;
	while(lista != NULL){
		caixa = novaCaixa(lista->valor);
		caixa->ant = fim;
		if(fim == NULL){
			copia = caixa;
		}
		else{
			fim->prox = caixa;
		}
		fim = caixa;
		lista = lista->prox;
	}
}

//e) op 'C' = crescente, op 'D' = decrescente
void ordenar(TpCaixa *lista, char op){
	TpCaixa *a, *b;
	int aux;
	for(a=lista; a!=NULL; a=a->prox){
		for(b=a->prox; b!=NULL; b=b->prox){
			if((op=='C' && a->valor > b->valor) || (op=='D' && a->valor < b->valor)){
				aux = a->valor;
				a->valor = b->valor;
				b->valor = aux;
			}
		}
	}
}

void exibir(TpCaixa *lista){
	while(lista != NULL){
		printf("%d ", lista->valor);
		lista = lista->prox;
	}
	printf("\n");
}

//serve para conferir se o ant de todo mundo ficou certo
void exibirInvertido(TpCaixa *lista){
	if(lista != NULL){
		while(lista->prox != NULL){
			lista = lista->prox;
		}
		while(lista != NULL){
			printf("%d ", lista->valor);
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
