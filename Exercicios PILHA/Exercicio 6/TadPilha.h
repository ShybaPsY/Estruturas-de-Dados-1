#define MAXPILHA 5000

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
void esvaziar(TpPilha &p);
char ultimoValor(TpPilha p);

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

void exibir(TpPilha p){
	while(!pilhaVazia(p.topo)){
		printf("\nPosicao %d: ", p.topo);
		printf("%c",retirar(p));
	}
}

void esvaziar(TpPilha &p){
	while(!pilhaVazia(p.topo)){
		printf("\nPosicao %d: ", p.topo);
		printf("%c", retirar(p));
	}
}

char ultimoValor(TpPilha p){
	return p.pilha[p.topo];
}
