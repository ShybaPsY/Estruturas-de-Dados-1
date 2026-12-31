#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "functions.h"

//Lista de recursividade, o numero da opcao e o numero do exercicio
//o cavalo, as 8 rainhas e o labirinto estao cada um na sua pasta

int menu(){
	int op;
	printf("\n\n 1 MDC pelo resto\n");
	printf(" 2 Potencia\n");
	printf(" 3 Funcao Rec\n");
	printf(" 4 Vetor invertido\n");
	printf(" 5 MDC por subtracao\n");
	printf(" 6 Palavras na ordem reversa\n");
	printf(" 7 Torre de Hanoi\n");
	printf(" 8 Fibonacci\n");
	printf(" 9 Resto da divisao\n");
	printf("10 Multiplicacao por somas\n");
	printf("11 Soma dos quadrados\n");
	printf(" 0 Sair\n");
	printf("Opcao: ");
	scanf("%d", &op);
	return op;
}

int main(){
	int vet[10] = {456, 123, 543, 997, 890, 547, 854};
	int op, x, y, cont;
	double base;
	char frase[100];
	
	op = menu();
	while(op != 0){
		switch(op){
			case 1:{
				printf("Dois inteiros positivos: ");
				scanf("%d %d", &x, &y);
				printf("MDC: %d", mdc(x, y));
				break;
			}
			case 2:{
				printf("Base e expoente: ");
				scanf("%lf %d", &base, &y);
				printf("Resultado: %.4f", potencia(base, y));
				break;
			}
			case 3:{
				cont = 0;
				x = Rec(5, 3, cont);
				printf("Rec(5,3) = %d\nChamadas: %d", x, cont);
				break;
			}
			case 4:{
				exibirInvertido(vet, 7);
				break;
			}
			case 5:{
				printf("Dois inteiros maiores que zero: ");
				scanf("%d %d", &x, &y);
				if(x>0 && y>0){
					printf("Recursivo: %d\nIterativo: %d", mdcSubtracao(x, y), mdcIterativo(x, y));
				}
				else{
					printf("Valores invalidos");
				}
				break;
			}
			case 6:{
				printf("Frase: ");
				fflush(stdin);
				gets(frase);
				PalavrasOrdemReversa(frase);
				break;
			}
			case 7:{
				printf("Quantidade de discos: ");
				scanf("%d", &x);
				cont = 0;
				hanoi(x, 'a', 'c', 'b', cont);
				printf("Movimentos: %d", cont);
				break;
			}
			case 8:{
				printf("Quantidade de termos: ");
				scanf("%d", &x);
				exibirFibonacci(x, 1, 1);
				printf("\n\n");
				compararFibonacci(35);
				break;
			}
			case 9:{
				printf("Dividendo e divisor: ");
				scanf("%d %d", &x, &y);
				if(x>=0 && y>0){
					printf("Resto: %d", resto(x, y));
				}
				else{
					printf("Valores invalidos");
				}
				break;
			}
			case 10:{
				printf("Dois numeros maiores que zero: ");
				scanf("%d %d", &x, &y);
				if(x>0 && y>0){
					printf("Resultado: %d", multiplicar(x, y));
				}
				else{
					printf("Valores invalidos");
				}
				break;
			}
			case 11:{
				printf("n: ");
				scanf("%d", &x);
				if(x >= 0){
					printf("Resultado: %d", somaQuadrados(x));
				}
				else{
					printf("Valor invalido");
				}
				break;
			}
		}
		op = menu();
	}
	
	return 0;
}
