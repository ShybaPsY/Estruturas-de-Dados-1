#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#define TFL 10
#define TFC 20

//Labirinto - acha um caminho do E ate o S
//# = parede, * = caminho, . = ja passou e nao deu em nada

bool procurarSaida(char lab[TFL][TFC+1], int lin, int col){
	bool achou=false;
	
	if(lin>=0 && lin<TFL && col>=0 && col<TFC){
		if(lab[lin][col] == 'S'){
			achou = true;
		}
		else{
			if(lab[lin][col] == ' ' || lab[lin][col] == 'E'){
				if(lab[lin][col] == ' '){
					lab[lin][col] = '*';
				}
				else{
					lab[lin][col] = 'e'; //marca para nao passar de novo na entrada
				}
				achou = procurarSaida(lab, lin, col+1);
				if(!achou){
					achou = procurarSaida(lab, lin+1, col);
				}
				if(!achou){
					achou = procurarSaida(lab, lin, col-1);
				}
				if(!achou){
					achou = procurarSaida(lab, lin-1, col);
				}
				if(!achou && lab[lin][col] == '*'){
					lab[lin][col] = '.';
				}
				if(lab[lin][col] == 'e'){
					lab[lin][col] = 'E';
				}
			}
		}
	}
	return achou;
}

void exibir(char lab[TFL][TFC+1]){
	int i;
	for(i=0; i<TFL; i++){
		printf("%s\n", lab[i]);
	}
}

int main(){
	char lab[TFL][TFC+1] = {
		"####################",
		"#E    #     #      #",
		"##### # ### # #### #",
		"#     #   # #    # #",
		"# ####### # #### # #",
		"#       # #      # #",
		"# ##### # ######## #",
		"#   # #            #",
		"### #   ##########S#",
		"####################"
	};
	
	exibir(lab);
	printf("\n");
	if(procurarSaida(lab, 1, 1)){
		exibir(lab);
	}
	else{
		printf("Nao tem saida\n");
	}
	
	getch();
	return 0;
}
