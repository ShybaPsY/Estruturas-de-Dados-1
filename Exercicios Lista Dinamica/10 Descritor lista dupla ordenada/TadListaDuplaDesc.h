struct TpCaixa{
	char nome[20];
	TpCaixa *ant, *prox;
};

struct TpDesc{
	TpCaixa *inicio, *fim;
	int qtde;
};

void inicializar(TpDesc &d){
	d.inicio = d.fim = NULL;
	d.qtde = 0;
}

TpCaixa *novaCaixa(const char nome[20]){
	TpCaixa *caixa = new TpCaixa;
	strcpy(caixa->nome, nome);
	caixa->ant = caixa->prox = NULL;
	return caixa;
}

void inserir(TpDesc &d, const char nome[20]){
	TpCaixa *caixa = novaCaixa(nome), *atual;
	if(d.inicio == NULL){
		d.inicio = d.fim = caixa;
	}
	else{
		if(stricmp(nome, d.inicio->nome) <= 0){
			caixa->prox = d.inicio;
			d.inicio->ant = caixa;
			d.inicio = caixa;
		}
		else{
			if(stricmp(nome, d.fim->nome) >= 0){
				caixa->ant = d.fim;
				d.fim->prox = caixa;
				d.fim = caixa;
			}
			else{
				atual = d.inicio->prox;
				while(stricmp(nome, atual->nome) > 0){
					atual = atual->prox;
				}
				caixa->prox = atual;
				caixa->ant = atual->ant;
				atual->ant->prox = caixa;
				atual->ant = caixa;
			}
		}
	}
	d.qtde++;
}

TpCaixa *busca(TpDesc d, const char nome[20]){
	while(d.inicio != NULL && stricmp(nome, d.inicio->nome) != 0){
		d.inicio = d.inicio->prox;
	}
	return d.inicio;
}

bool excluir(TpDesc &d, const char nome[20]){
	TpCaixa *temp = busca(d, nome);
	if(temp == NULL){
		return false;
	}
	else{
		if(temp == d.inicio){
			d.inicio = temp->prox;
		}
		else{
			temp->ant->prox = temp->prox;
		}
		if(temp == d.fim){
			d.fim = temp->ant;
		}
		else{
			temp->prox->ant = temp->ant;
		}
		delete(temp);
		d.qtde--;
		return true;
	}
}

void exibir(TpDesc d){
	printf("(%d) ", d.qtde);
	while(d.inicio != NULL){
		printf("%s ", d.inicio->nome);
		d.inicio = d.inicio->prox;
	}
	printf("\n");
}

void exibirInvertido(TpDesc d){
	printf("(%d) ", d.qtde);
	while(d.fim != NULL){
		printf("%s ", d.fim->nome);
		d.fim = d.fim->ant;
	}
	printf("\n");
}
