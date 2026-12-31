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

//Exercicio 7 - diz se a palavra e palindromo

bool palindromo(char palavra[MAXPILHA]){
	TpPilha p;
	int i;
	inicializar(p);
	
	for(i=0; palavra[i]!='\0'; i++){
		inserir(p, toupper(palavra[i]));
	}
	//tirando da pilha a palavra sai de tras para frente
	i=0;
	while(!pilhaVazia(p.topo) && toupper(palavra[i]) == ultimoValor(p)){
		retirar(p);
		i++;
	}
	return pilhaVazia(p.topo);
}

int main(){
	char palavra[MAXPILHA];
	
	printf("Palavra (vazio para sair): ");
	gets(palavra);
	while(strcmp(palavra, "\0") != 0){
		if(palindromo(palavra)){
			printf("%s - E PALINDROMO\n\n", palavra);
		}
		else{
			printf("%s - NAO E PALINDROMO\n\n", palavra);
		}
		printf("Palavra (vazio para sair): ");
		gets(palavra);
	}
	
	return 0;
}
