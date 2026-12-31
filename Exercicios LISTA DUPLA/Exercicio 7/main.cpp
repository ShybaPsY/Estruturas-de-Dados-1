#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadListaDupla.h"

//Exercicio 7 - rotacionar uma lista de comandos

int main(){
	TpCaixa *lista;
	char comando[50];
	int n;
	inicializar(lista);
	
	printf("Comando (vazio para sair): ");
	gets(comando);
	while(strcmp(comando, "\0") != 0){
		inserirFim(lista, comando);
		printf("Comando (vazio para sair): ");
		gets(comando);
	}
	exibir(lista);
	
	printf("\nRotacionar quantas vezes (negativo = esquerda, 0 = sair)? ");
	scanf("%d", &n);
	while(n != 0){
		rotacionar(lista, n);
		exibir(lista);
		printf("\nRotacionar quantas vezes (negativo = esquerda, 0 = sair)? ");
		scanf("%d", &n);
	}
	esvaziar(lista);
	
	return 0;
}
