#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadConjunto.h"

//Exercicio 6 - ConjuntoInteiros

void lerConjunto(TpCaixa *&conjunto){
	int i, qtde, aux;
	printf("Quantos elementos? ");
	scanf("%d", &qtde);
	for(i=0; i<qtde; i++){
		scanf("%d", &aux);
		inserir(conjunto, aux);
	}
}

int main(){
	TpCaixa *a, *b, *c;
	int aux;
	inicializar(a);
	inicializar(b);
	
	printf("Conjunto A\n");
	lerConjunto(a);
	printf("Conjunto B\n");
	lerConjunto(b);
	printf("A = ");
	exibir(a);
	printf("B = ");
	exibir(b);
	
	uniao(a, b, c);
	printf("Uniao: ");
	exibir(c);
	esvaziar(c);
	
	intersecao(a, b, c);
	printf("Intersecao: ");
	exibir(c);
	esvaziar(c);
	
	diferenca(a, b, c);
	printf("A - B: ");
	exibir(c);
	esvaziar(c);
	
	diferenca(b, a, c);
	printf("B - A: ");
	exibir(c);
	esvaziar(c);
	
	printf("Elemento para procurar no conjunto A: ");
	scanf("%d", &aux);
	if(pertence(a, aux)){
		printf("%d pertence ao conjunto A\n", aux);
	}
	else{
		printf("%d nao pertence ao conjunto A\n", aux);
	}
	esvaziar(a);
	esvaziar(b);
	
	getch();
	return 0;
}
