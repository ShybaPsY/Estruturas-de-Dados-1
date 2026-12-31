#define MAXFILA 10

//fila circular com prioridades: A = alta, B = media, C = baixa

struct TpElemento{
	int valor;
	char prioridade;
};

struct TpFilaCirc{
	TpElemento fila[MAXFILA];
	int fim, inicio, qtde;
};

void inicializar(TpFilaCirc &f);
void inserir(TpFilaCirc &f, TpElemento aux);
TpElemento retirar(TpFilaCirc &f);
bool filaCheia(int qtde);
bool filaVazia(int qtde);
void exibir(TpFilaCirc f);

void inicializar(TpFilaCirc &f){
	f.fim = -1;
	f.inicio = 0;
	f.qtde = 0;
}

int anterior(int pos){
	if(pos == 0){
		return MAXFILA-1;
	}
	else{
		return pos-1;
	}
}

//entra no fim e vai trocando com o anterior enquanto ele tiver prioridade menor
//'A' < 'B' < 'C', entao a letra maior e a prioridade menor
void inserir(TpFilaCirc &f, TpElemento aux){
	int i;
	TpElemento temp;
	
	if(f.fim == MAXFILA-1){
		f.fim = 0;
	}
	else{
		f.fim++;
	}
	f.fila[f.fim] = aux;
	f.qtde++;
	
	i = f.fim;
	while(i != f.inicio && f.fila[anterior(i)].prioridade > f.fila[i].prioridade){
		temp = f.fila[i];
		f.fila[i] = f.fila[anterior(i)];
		f.fila[anterior(i)] = temp;
		i = anterior(i);
	}
}

TpElemento retirar(TpFilaCirc &f){
	TpElemento aux = f.fila[f.inicio];
	if(f.inicio == MAXFILA-1){
		f.inicio = 0;
	}
	else{
		f.inicio++;
	}
	f.qtde--;
	return aux;
}

bool filaCheia(int qtde){
	return qtde == MAXFILA;
}

bool filaVazia(int qtde){
	return qtde == 0;
}

void exibir(TpFilaCirc f){
	TpElemento aux;
	if(filaVazia(f.qtde)){
		printf("Fila vazia");
	}
	while(!filaVazia(f.qtde)){
		aux = retirar(f);
		printf("[%d %c] ", aux.valor, aux.prioridade);
	}
	printf("\n");
}
