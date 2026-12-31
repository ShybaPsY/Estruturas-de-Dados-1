#define MAXPILHA 50

//pilha de palavras, a palavra volta por parametro no retirar

struct TpPilha{
	char pilha[MAXPILHA][100];
	int topo;
};

void inicializar(TpPilha &p);
void inserir(TpPilha &p, char aux[100]);
bool pilhaCheia(int topo);
bool pilhaVazia(int topo);
void retirar(TpPilha &p, char aux[100]);

void inicializar(TpPilha &p){
	p.topo = -1;
}

void inserir(TpPilha &p, char aux[100]){
	strcpy(p.pilha[++p.topo], aux);
}

bool pilhaCheia(int topo){
	return topo == MAXPILHA-1;
}

bool pilhaVazia(int topo){
	return topo == -1;
}

void retirar(TpPilha &p, char aux[100]){
	strcpy(aux, p.pilha[p.topo--]);
}
