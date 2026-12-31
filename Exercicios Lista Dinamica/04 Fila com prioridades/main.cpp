#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadFilaPrior.h"


int main(){
	TpCaixa *inicio, *fim;
	char nome[20], prioridade;
	inicializar(inicio, fim);
	
	inserir(inicio, fim, "Eva", 'B');
	inserir(inicio, fim, "Ana", 'C');
	inserir(inicio, fim, "Ivo", 'A');
	inserir(inicio, fim, "Rui", 'B');
	
	printf("Fila: ");
	exibir(inicio);
	while(!filaVazia(inicio)){
		retirar(inicio, fim, nome, prioridade);
		printf("Retirado: %s (%c)\n", nome, prioridade);
	}
	
	getch();
	return 0;
}
