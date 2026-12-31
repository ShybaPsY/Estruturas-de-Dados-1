#define MAXFILA 10

struct TpVeiculo{
	int numero;
	int chegada;
};

struct TpFilaCirc{
	TpVeiculo fila[MAXFILA];
	int fim, inicio, qtde;
};

void inicializar(TpFilaCirc &f);
void inserir(TpFilaCirc &f, TpVeiculo aux);
TpVeiculo retirar(TpFilaCirc &f);
bool filaCheia(int qtde);
bool filaVazia(int qtde);
void exibir(TpFilaCirc f);

void inicializar(TpFilaCirc &f){
	f.fim = -1;
	f.inicio = 0;
	f.qtde = 0;
}

void inserir(TpFilaCirc &f, TpVeiculo aux){
	if(f.fim == MAXFILA-1){
		f.fim = 0;
	}
	else{
		f.fim++;
	}
	
	f.fila[f.fim] = aux;
	f.qtde++;
}

TpVeiculo retirar(TpFilaCirc &f){
	TpVeiculo aux = f.fila[f.inicio];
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
	if(filaVazia(f.qtde)){
		printf(" vazia");
	}
	while(!filaVazia(f.qtde)){
		printf(" [%d]", retirar(f).numero);
	}
}
