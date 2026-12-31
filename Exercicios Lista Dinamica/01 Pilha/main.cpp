#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadPilhaDinamica.h"


int main(){
	TpCaixa *topo;
	inicializar(topo);
	
	inserir(topo, 16);
	inserir(topo, 34);
	inserir(topo, 23);
	inserir(topo, 15);
	
	printf("Pilha: ");
	exibir(topo);
	printf("Retirado: %d\n", retirar(topo));
	printf("Topo: %d\n", ultimoValor(topo));
	printf("Pilha: ");
	exibir(topo);
	esvaziar(topo);
	
	getch();
	return 0;
}
