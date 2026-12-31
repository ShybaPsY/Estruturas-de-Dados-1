#define MAXPILHA 10

struct TpPilha{
	char pilha[MAXPILHA];
	int topo;
};

void inicializar(TpPilha &p);
void inserir(TpPilha &p, char aux);
bool pilhaCheia(int topo);
bool pilhaVazia(int topo);
char retirar(TpPilha &p);
void exibir(TpPilha p);

void inicializar(TpPilha &p){
	p.topo = -1;
}

void inserir(TpPilha &p, char aux){
	p.pilha[++p.topo] = aux;
}

bool pilhaCheia(int topo){
	return topo == MAXPILHA-1;
}

bool pilhaVazia(int topo){
	return topo == -1;
}

char retirar(TpPilha &p){
	return p.pilha[p.topo--];
}

//em uma linha so, da base para o topo
void exibir(TpPilha p){
	int i;
	for(i=0; i<=p.topo; i++){
		printf("%c ", p.pilha[i]);
	}
}
