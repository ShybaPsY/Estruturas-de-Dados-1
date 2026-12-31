#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadFilaDesc.h"


int main(){
	TpDesc d;
	char nome[20];
	inicializar(d);
	
	inserir(d, "Ivo");
	inserir(d, "Eva");
	inserir(d, "Rui");
	inserir(d, "Ana");
	
	printf("Fila: ");
	exibir(d);
	while(!filaVazia(d.qtde)){
		retirar(d, nome);
		printf("Retirado: %s, fila: ", nome);
		exibir(d);
	}
	
	getch();
	return 0;
}
