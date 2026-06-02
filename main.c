#include <stdio.h>
#include <windows.h>
#include "grafo.h"
#include "setup.h"

int main () {
	int opcao = 0;
	Grafo* grf = novoGrafo();
	
	grf = setupPronto(grf);
	printf("Sucesso ao carregar setup\n\n");
	
	while (opcao != 6) {
		system("pause");
		system("cls");
		menu();
		scanf("%d", &opcao);
		
		if (opcao == 1) {
			novoAeroporto(grf);
		} else if (opcao == 2) {
			novoVoo(grf);
		} else if (opcao == 3) {
			removeVoo(grf);
		} else if (opcao == 4) {
			listarVoos(grf);
		} else if (opcao == 5) {
			listarTrajetos(grf);
		} else if (opcao == 6) {
			break;
		} else {
			printf("\nOpcao Invalida, tente novamente!\n\n");
			getchar();
		}
	}
		
	return 0;
}
