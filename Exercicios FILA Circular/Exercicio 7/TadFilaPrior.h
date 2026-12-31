#define MAXFILA 10

//fila com prioridades: A = alta, B = media, C = baixa

struct TpVeiculo{
	char id[20], cor[20], fab[20];
	char prioridade;
};

struct TpFila{
	TpVeiculo fila[MAXFILA];
	int fim;
};

void inicializar(TpFila &f);
void inserir(TpFila &f, TpVeiculo aux);
TpVeiculo retirar(TpFila &f);
bool filaCheia(int fim);
bool filaVazia(int fim);
void exibir(TpFila f);

void inicializar(TpFila &f){
	f.fim = -1;
}

void inserir(TpFila &f, TpVeiculo aux){
	int i;
	TpVeiculo temp;
	f.fila[++f.fim] = aux;
	i = f.fim;
	while(i>0 && f.fila[i].prioridade < f.fila[i-1].prioridade){
		temp = f.fila[i];
		f.fila[i] = f.fila[i-1];
		f.fila[i-1] = temp;
		i--;
	}
}

TpVeiculo retirar(TpFila &f){
	TpVeiculo aux = f.fila[0];
	for(int i=0; i<f.fim; i++){
		f.fila[i] = f.fila[i+1];
	}
	f.fim--;
	return aux;
}

bool filaCheia(int fim){
	return fim == MAXFILA-1;
}

bool filaVazia(int fim){
	return fim == -1;
}

void exibir(TpFila f){
	TpVeiculo aux;
	if(filaVazia(f.fim)){
		printf("Fila vazia\n");
	}
	while(!filaVazia(f.fim)){
		aux = retirar(f);
		printf("%c | %s | %s | %s\n", aux.prioridade, aux.id, aux.cor, aux.fab);
	}
}
