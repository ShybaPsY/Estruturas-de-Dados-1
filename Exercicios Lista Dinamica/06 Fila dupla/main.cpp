#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadFilaDupla.h"


int main(){
	TpCaixa *inicio, *fim;
	char nome[20];
	inicializar(inicio, fim);
	
	inserir(inicio, fim, "Ivo");
	inserir(inicio, fim, "Eva");
	inserir(inicio, fim, "Rui");
	inserir(inicio, fim, "Ana");
	inserir(inicio, fim, "Abel");
	
	printf("Fila: ");
	exibir(inicio);
	printf("Invertida: ");
	exibirInvertido(fim);
	while(!filaVazia(inicio)){
		retirar(inicio, fim, nome);
		printf("Retirado: %s\n", nome);
	}
	
	getch();
	return 0;
}
