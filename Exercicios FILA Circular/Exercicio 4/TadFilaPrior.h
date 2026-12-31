#define MAXFILA 20

//fila com prioridade: 2 = gestante, 1 = idoso, 0 = outros

struct TpPessoa{
	int prioridade;
	int chegada;
};

struct TpFila{
	TpPessoa fila[MAXFILA];
	int fim;
};

void inicializar(TpFila &f);
void inserir(TpFila &f, TpPessoa aux);
TpPessoa retirar(TpFila &f);
bool filaCheia(int fim);
bool filaVazia(int fim);

void inicializar(TpFila &f){
	f.fim = -1;
}

//entra no fim e vai passando na frente de quem tem prioridade menor
void inserir(TpFila &f, TpPessoa aux){
	int i;
	TpPessoa temp;
	f.fila[++f.fim] = aux;
	i = f.fim;
	while(i>0 && f.fila[i].prioridade > f.fila[i-1].prioridade){
		temp = f.fila[i];
		f.fila[i] = f.fila[i-1];
		f.fila[i-1] = temp;
		i--;
	}
}

TpPessoa retirar(TpFila &f){
	TpPessoa aux = f.fila[0];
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
