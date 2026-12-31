#define MAXFILA 10

struct TpTarefa{
	int tipo;
	int tempo;
};

struct TpFilaCirc{
	TpTarefa fila[MAXFILA];
	int fim, inicio, qtde;
};

void inicializar(TpFilaCirc &f);
void inserir(TpFilaCirc &f, TpTarefa aux);
TpTarefa retirar(TpFilaCirc &f);
bool filaCheia(int qtde);
bool filaVazia(int qtde);

void inicializar(TpFilaCirc &f){
	f.fim = -1;
	f.inicio = 0;
	f.qtde = 0;
}

void inserir(TpFilaCirc &f, TpTarefa aux){
	if(f.fim == MAXFILA-1){
		f.fim = 0;
	}
	else{
		f.fim++;
	}
	
	f.fila[f.fim] = aux;
	f.qtde++;
}

TpTarefa retirar(TpFilaCirc &f){
	TpTarefa aux = f.fila[f.inicio];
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
