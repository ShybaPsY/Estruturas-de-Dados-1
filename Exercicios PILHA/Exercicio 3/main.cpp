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

//Exercicio 3 - resolve uma expressao pos-fixada, cada operando tem 1 digito

bool calcular(char exp[100], int &resultado){
	TpPilha p;
	int i, n1, n2;
	bool erro = false;
	inicializar(p);
	
	for(i=0; exp[i]!='\0' && !erro; i++){
		if(exp[i] != ' '){
			if(isdigit(exp[i])){
				if(!pilhaCheia(p.topo)){
					inserir(p, exp[i]-'0');
				}
				else{
					erro = true;
				}
			}
			else{
				if(p.topo < 1){
					erro = true;
				}
				else{
					n2 = retirar(p); //o segundo operando sai primeiro
					n1 = retirar(p);
					switch(exp[i]){
						case '+':{
							inserir(p, n1+n2);
							break;
						}
						case '-':{
							inserir(p, n1-n2);
							break;
						}
						case '*':{
							inserir(p, n1*n2);
							break;
						}
						case '/':{
							if(n2 == 0)
								erro = true;
							else
								inserir(p, n1/n2);
							break;
						}
						default:{
							erro = true;
						}
					}
				}
			}
		}
	}
	
	if(!erro && p.topo == 0){
		resultado = retirar(p);
		return true;
	}
	else{
		return false;
	}
}

int main(){
	char exp[100];
	int resultado;
	
	printf("Expressao pos-fixada (vazio para sair): ");
	gets(exp);
	while(strcmp(exp, "\0") != 0){
		if(calcular(exp, resultado)){
			printf("Resultado: %d\n\n", resultado);
		}
		else{
			printf("Expressao invalida\n\n");
		}
		printf("Expressao pos-fixada (vazio para sair): ");
		gets(exp);
	}
	
	return 0;
}
