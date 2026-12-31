#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadPilha.h"

//Exercicio 8 - Torre de Hanoi, cada haste e uma pilha

void exibirHaste(TpPilha p, char nome){
	int i;
	printf("\n%c: ", nome);
	for(i=0; i<=p.topo; i++){
		printf("%d ", p.pilha[i]);
	}
}

//entre duas hastes so existe um movimento permitido, o do disco menor
void mover(TpPilha &p1, char nome1, TpPilha &p2, char nome2){
	if(pilhaVazia(p2.topo) || (!pilhaVazia(p1.topo) && ultimoValor(p1) < ultimoValor(p2))){
		printf("\n\nDisco %d: %c -> %c", ultimoValor(p1), nome1, nome2);
		inserir(p2, retirar(p1));
	}
	else{
		printf("\n\nDisco %d: %c -> %c", ultimoValor(p2), nome2, nome1);
		inserir(p1, retirar(p2));
	}
}

int main(){
	TpPilha a, b, c;
	int n, i, total;
	inicializar(a);
	inicializar(b);
	inicializar(c);
	
	do{
		printf("Quantidade de discos (1 a %d): ", MAXPILHA);
		scanf("%d", &n);
	}while(n<1 || n>MAXPILHA);
	
	for(i=n; i>0; i--){
		inserir(a, i);
	}
	exibirHaste(a, 'a');
	exibirHaste(b, 'b');
	exibirHaste(c, 'c');
	
	//sao 2^n - 1 movimentos, sempre na mesma ordem de hastes
	//quando n e par, a ordem do b e do c inverte
	total = (int)pow(2.0, n) - 1;
	for(i=1; i<=total; i++){
		if(n%2 == 1){
			switch(i%3){
				case 1:{
					mover(a, 'a', c, 'c');
					break;
				}
				case 2:{
					mover(a, 'a', b, 'b');
					break;
				}
				case 0:{
					mover(b, 'b', c, 'c');
					break;
				}
			}
		}
		else{
			switch(i%3){
				case 1:{
					mover(a, 'a', b, 'b');
					break;
				}
				case 2:{
					mover(a, 'a', c, 'c');
					break;
				}
				case 0:{
					mover(b, 'b', c, 'c');
					break;
				}
			}
		}
		exibirHaste(a, 'a');
		exibirHaste(b, 'b');
		exibirHaste(c, 'c');
	}
	printf("\n\nTotal de movimentos: %d\n", total);
	
	getch();
	return 0;
}
