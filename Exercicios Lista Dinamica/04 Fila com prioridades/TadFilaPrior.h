//prioridades: A = alta, B = media, C = baixa

struct TpCaixa{
	char nome[20], prioridade;
	TpCaixa *prox;
};

void inicializar(TpCaixa *&inicio, TpCaixa *&fim){
	inicio = fim = NULL;
}

bool filaVazia(TpCaixa *inicio){
	return inicio == NULL;
}

TpCaixa *novaCaixa(const char nome[20], char prioridade){
	TpCaixa *caixa = new TpCaixa;
	strcpy(caixa->nome, nome);
	caixa->prioridade = prioridade;
	caixa->prox = NULL;
	return caixa;
}

void inserir(TpCaixa *&inicio, TpCaixa *&fim, const char nome[20], char prioridade){
	TpCaixa *caixa = novaCaixa(nome, prioridade), *atual;
	if(inicio == NULL){
		inicio = fim = caixa;
	}
	else{
		if(prioridade >= fim->prioridade){ //vai para o fim
			fim->prox = caixa;
			fim = caixa;
		}
		else{
			if(prioridade < inicio->prioridade){ //vai para o inicio
				caixa->prox = inicio;
				inicio = caixa;
			}
			else{
				atual = inicio;
				while(atual->prox->prioridade <= prioridade){
					atual = atual->prox;
				}
				caixa->prox = atual->prox;
				atual->prox = caixa;
			}
		}
	}
}

void retirar(TpCaixa *&inicio, TpCaixa *&fim, char nome[20], char &prioridade){
	TpCaixa *temp = inicio;
	strcpy(nome, temp->nome);
	prioridade = temp->prioridade;
	inicio = temp->prox;
	if(inicio == NULL){
		fim = NULL;
	}
	delete(temp);
}

void exibir(TpCaixa *inicio){
	while(inicio != NULL){
		printf("[%s %c] ", inicio->nome, inicio->prioridade);
		inicio = inicio->prox;
	}
	printf("\n");
}
