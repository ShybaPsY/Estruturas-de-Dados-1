#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadFilaDinamica.h"


int main(){
	TpCaixa *inicio, *fim;
	char nome[20];
	inicializar(inicio, fim);
	
	inserir(inicio, fim, "Ivo");
	inserir(inicio, fim, "Eva");
	inserir(inicio, fim, "Rui");
	inserir(inicio, fim, "Ana");
	
	printf("Fila: ");
	exibir(inicio);
	retirar(inicio, fim, nome);
	printf("Retirado: %s\n", nome);
	printf("Fila: ");
	exibir(inicio);
	esvaziar(inicio, fim);
	
	getch();
	return 0;
}
