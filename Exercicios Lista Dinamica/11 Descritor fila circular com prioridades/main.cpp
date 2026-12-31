#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadFilaCircPriorDesc.h"


int main(){
	TpDesc d;
	char nome[20];
	int prioridade;
	inicializar(d);
	
	inserir(d, "Rui", 3);
	inserir(d, "Eva", 2);
	inserir(d, "Abel", 1);
	inserir(d, "Ivo", 2);
	inserir(d, "Ana", 1);
	
	printf("Fila: ");
	exibir(d);
	while(!filaVazia(d.qtde)){
		retirar(d, nome, prioridade);
		printf("Retirado: %s (%d), fila: ", nome, prioridade);
		exibir(d);
	}
	
	getch();
	return 0;
}
