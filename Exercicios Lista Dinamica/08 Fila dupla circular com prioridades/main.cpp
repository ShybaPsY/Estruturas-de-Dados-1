#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadFilaDuplaCircPrior.h"


int main(){
	TpCaixa *inicio, *fim;
	char nome[20];
	int prioridade;
	inicializar(inicio, fim);
	
	inserir(inicio, fim, "Eva", 2);
	inserir(inicio, fim, "Rui", 3);
	inserir(inicio, fim, "Abel", 1);
	inserir(inicio, fim, "Ivo", 2);
	inserir(inicio, fim, "Ana", 1);
	
	printf("Fila: ");
	exibir(inicio);
	printf("Inicio: %s, fim: %s\n", inicio->nome, fim->nome);
	while(!filaVazia(inicio)){
		retirar(inicio, fim, nome, prioridade);
		printf("Retirado: %s (%d)\n", nome, prioridade);
	}
	exibir(inicio);
	
	getch();
	return 0;
}
