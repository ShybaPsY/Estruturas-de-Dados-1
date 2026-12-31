#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#define N 8

//8 rainhas - nenhuma pode estar na mesma linha, coluna ou diagonal de outra
//vet[coluna] = linha onde esta a rainha daquela coluna

bool podeColocar(int vet[N], int col, int lin){
	int i=0;
	while(i<col && vet[i]!=lin && abs(vet[i]-lin)!=col-i){
		i++;
	}
	return i==col;
}

void exibir(int vet[N]){
	int lin, col;
	for(lin=0; lin<N; lin++){
		for(col=0; col<N; col++){
			if(vet[col] == lin){
				printf("R ");
			}
			else{
				printf(". ");
			}
		}
		printf("\n");
	}
}

void rainhas(int vet[N], int col, int &solucoes){
	int lin;
	if(col == N){
		solucoes++;
		if(solucoes == 1){ //mostra so a primeira
			exibir(vet);
		}
	}
	else{
		for(lin=0; lin<N; lin++){
			if(podeColocar(vet, col, lin)){
				vet[col] = lin;
				rainhas(vet, col+1, solucoes);
			}
		}
	}
}

int main(){
	int vet[N], solucoes=0;
	
	rainhas(vet, 0, solucoes);
	printf("\nTotal de solucoes: %d\n", solucoes);
	
	getch();
	return 0;
}
