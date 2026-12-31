#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#define MAXTAB 8

//Passeio do cavalo - passa por todas as casas sem repetir nenhuma
//testa primeiro a casa que tem menos saidas, senao no 8x8 demora demais

int movLin[8] = {-2, -1, 1, 2, 2, 1, -1, -2};
int movCol[8] = {1, 2, 2, 1, -1, -2, -2, -1};

bool livre(int tab[MAXTAB][MAXTAB], int n, int lin, int col){
	return lin>=0 && lin<n && col>=0 && col<n && tab[lin][col]==0;
}

int contarSaidas(int tab[MAXTAB][MAXTAB], int n, int lin, int col){
	int i, cont=0;
	for(i=0; i<8; i++){
		if(livre(tab, n, lin+movLin[i], col+movCol[i])){
			cont++;
		}
	}
	return cont;
}

bool passeio(int tab[MAXTAB][MAXTAB], int n, int lin, int col, int passo){
	int i, j, melhor, saidas, menor;
	bool usado[8], achou=false;
	
	tab[lin][col] = passo;
	if(passo == n*n){
		achou = true;
	}
	else{
		for(i=0; i<8; i++){
			usado[i] = !livre(tab, n, lin+movLin[i], col+movCol[i]);
		}
		for(j=0; j<8 && !achou; j++){
			//escolhe entre os que faltam o que tem menos saidas
			melhor = -1;
			menor = 9;
			for(i=0; i<8; i++){
				if(!usado[i]){
					saidas = contarSaidas(tab, n, lin+movLin[i], col+movCol[i]);
					if(saidas < menor){
						menor = saidas;
						melhor = i;
					}
				}
			}
			if(melhor != -1){
				usado[melhor] = true;
				achou = passeio(tab, n, lin+movLin[melhor], col+movCol[melhor], passo+1);
			}
		}
		if(!achou){
			tab[lin][col] = 0; //nao deu, volta
		}
	}
	return achou;
}

int main(){
	int tab[MAXTAB][MAXTAB], n, lin, col, i, j;
	
	do{
		printf("Tamanho do tabuleiro (1 a %d): ", MAXTAB);
		scanf("%d", &n);
	}while(n<1 || n>MAXTAB);
	do{
		printf("Linha e coluna inicial (1 a %d): ", n);
		scanf("%d %d", &lin, &col);
	}while(lin<1 || lin>n || col<1 || col>n);
	
	for(i=0; i<n; i++){
		for(j=0; j<n; j++){
			tab[i][j] = 0;
		}
	}
	
	if(passeio(tab, n, lin-1, col-1, 1)){
		for(i=0; i<n; i++){
			for(j=0; j<n; j++){
				printf("%d\t", tab[i][j]);
			}
			printf("\n");
		}
	}
	else{
		printf("Nao tem solucao\n");
	}
	
	getch();
	return 0;
}
