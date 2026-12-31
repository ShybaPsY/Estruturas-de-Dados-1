//Exercicio 1
int mdc(int x, int y){
	if(y == 0){
		return x;
	}
	else{
		return mdc(y, x%y);
	}
}

//Exercicio 2
double potencia(double x, int y){
	if(y == 0){
		return 1;
	}
	else{
		if(y < 0){
			return 1/potencia(x, -y);
		}
		else{
			return x*potencia(x, y-1);
		}
	}
}

//Exercicio 3 - a funcao e da lista, so acrescentei o contador de chamadas
//a) Rec(5,3) = 10
//b) sao 19 chamadas, contando a primeira
int Rec(int n, int m, int &chamadas){
	chamadas++;
	if(n==m || n==0){
		return 1;
	}
	else{
		return Rec(n-1, m, chamadas) + Rec(n-1, m+1, chamadas);
	}
}

//Exercicio 4
void exibirInvertido(int vet[10], int tl){
	if(tl > 0){
		printf("%d ", vet[tl-1]);
		exibirInvertido(vet, tl-1);
	}
}

//Exercicio 5
int mdcSubtracao(int x, int y){
	if(x == y){
		return y;
	}
	else{
		if(x < y){
			return mdcSubtracao(y, x);
		}
		else{
			return mdcSubtracao(x-y, y);
		}
	}
}

int mdcIterativo(int x, int y){
	while(x != y){
		if(x < y){
			y = y-x;
		}
		else{
			x = x-y;
		}
	}
	return x;
}

//Exercicio 6 - separa uma palavra, chama para o resto e so depois escreve
void ordemReversa(char frase[100], int i){
	char palavra[100];
	int j=0;
	while(frase[i] == ' '){
		i++;
	}
	if(frase[i] != '\0'){
		while(frase[i] != ' ' && frase[i] != '\0'){
			palavra[j++] = frase[i++];
		}
		palavra[j] = '\0';
		ordemReversa(frase, i);
		printf("%s ", palavra);
	}
}

void PalavrasOrdemReversa(char frase[100]){
	ordemReversa(frase, 0);
}

//Exercicio 7
void hanoi(int n, char origem, char destino, char auxiliar, int &movimentos){
	if(n > 0){
		hanoi(n-1, origem, auxiliar, destino, movimentos);
		movimentos++;
		printf("Disco %d: %c -> %c\n", n, origem, destino);
		hanoi(n-1, auxiliar, destino, origem, movimentos);
	}
}

//Exercicio 8 a) - da sim, cada chamada escreve um termo e leva os dois proximos
void exibirFibonacci(int n, long atual, long proximo){
	if(n > 0){
		printf("%ld ", atual);
		exibirFibonacci(n-1, proximo, atual+proximo);
	}
}

//Exercicio 8 b)
long fibRecursivo(int n){
	if(n < 2){
		return n;
	}
	else{
		return fibRecursivo(n-2) + fibRecursivo(n-1);
	}
}

long fibIterativo(int n){
	long a=0, b=1, aux;
	int i;
	for(i=0; i<n; i++){
		aux = a+b;
		a = b;
		b = aux;
	}
	return a;
}

void compararFibonacci(int maximo){
	clock_t inicio;
	double tempoRec, tempoIte;
	long valor;
	int n;
	printf("n\tRecursiva (s)\tIterativa (s)\tF(n)\n");
	for(n=5; n<=maximo; n+=5){
		inicio = clock();
		valor = fibRecursivo(n);
		tempoRec = (double)(clock()-inicio)/CLOCKS_PER_SEC;
		inicio = clock();
		valor = fibIterativo(n);
		tempoIte = (double)(clock()-inicio)/CLOCKS_PER_SEC;
		printf("%d\t%.4f\t\t%.4f\t\t%ld\n", n, tempoRec, tempoIte, valor);
	}
}

//Exercicio 9
int resto(int x, int y){
	if(x < y){
		return x;
	}
	else{
		return resto(x-y, y);
	}
}

//Exercicio 10
int multiplicar(int x, int y){
	if(y == 1){
		return x;
	}
	else{
		return x + multiplicar(x, y-1);
	}
}

//Exercicio 11 - somatorio de i*i, com i de 1 ate n
int somaQuadrados(int n){
	if(n == 0){
		return 0;
	}
	else{
		return n*n + somaQuadrados(n-1);
	}
}
