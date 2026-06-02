#include <stdio.h>
#include <string.h>
#include "setup.h"
#include "grafo.h"

void menu() {
    printf("========================================\n");
    printf("      SISTEMA DE GERENCIAMENTO DE VOOS\n");
    printf("========================================\n");
    printf("1 - Cadastrar Aeroporto\n");
    printf("2 - Cadastrar Voo\n");
    printf("3 - Remover Voo\n");
    printf("4 - Listar Voos de um Aeroporto\n");
    printf("5 - Listar Trajetos entre Aeroportos\n");
    printf("6 - Sair\n");
    printf("========================================\n");
    printf("Opcao: ");
}

void novoAeroporto(Grafo* grf) {
	
	char codigo[4];
	char nome[100];
	
	printf("Qual o codigo do aeroporto? (Max. 3 digitos)\n");
	scanf("%3s", codigo);
	getchar();                   //limpa o buffer para não pular o fgets a seguir
	
	printf("E qual o nome do aeroporto a ser cadastrado?\n");
	fgets(nome, sizeof(nome), stdin);
	nome[strcspn(nome, "\n")] = '\0';

    if (buscaVertice(grf->raiz, codigo) != NULL) {
        printf("Aeroporto ja cadastrado!\n");
        return;
    }

    Linha* novo = criaVertice(nome, codigo);

    if (novo == NULL) {
        printf("Erro ao criar Aeroporto!\n");
        return;
    }

    grf->raiz = adicionaVertice(grf->raiz, novo);

    grf->numVertices++;

    printf("Aeroporto cadastrado com sucesso!\n");
}

void novoVoo(Grafo* grf) {

    char origem[4];
    char destino[4];
    int distancia;

    printf("Codigo do aeroporto de origem: ");
    scanf("%3s", origem);

    printf("Codigo do aeroporto de destino: ");
    scanf("%3s", destino);

    printf("Distancia do voo (km): ");
    scanf("%d", &distancia);

    Linha* aeroportoOrigem =
        buscaVertice(grf->raiz, origem);

    if (aeroportoOrigem == NULL) {

        char nome[100];

        printf("\nAeroporto %s nao encontrado.\n", origem);
        printf("Digite o nome do aeroporto de origem: ");

        getchar(); // consome '\n' do scanf anterior

        fgets(nome, sizeof(nome), stdin);
        nome[strcspn(nome, "\n")] = '\0';

        Linha* novo = criaVertice(nome, origem);

        if (novo == NULL) {
            printf("Erro ao criar aeroporto!\n");
            return;
        }

        grf->raiz = adicionaVertice(grf->raiz, novo);
        grf->numVertices++;
        
        aeroportoOrigem =
            buscaVertice(grf->raiz, origem);

        printf("Aeroporto criado com sucesso!\n");
    }

    Linha* aeroportoDestino =
        buscaVertice(grf->raiz, destino);

    if (aeroportoDestino == NULL) {

        char nome[100];

        printf("\nAeroporto %s nao encontrado.\n", destino);
        printf("Digite o nome do aeroporto de destino: ");

        getchar();

        fgets(nome, sizeof(nome), stdin);
        nome[strcspn(nome, "\n")] = '\0';

        Linha* novo = criaVertice(nome, destino);

        if (novo == NULL) {
            printf("Erro ao criar aeroporto!\n");
            return;
        }

        grf->raiz = adicionaVertice(grf->raiz, novo);
        grf->numVertices++;

        aeroportoDestino =
            buscaVertice(grf->raiz, destino);

        printf("Aeroporto criado com sucesso!\n");
    }

    if (buscaAresta(aeroportoOrigem->voos, destino) != NULL) {
        printf("Este voo ja existe!\n");
        return;
    }

    NoDist* novoVoo =
        criaAresta(destino, distancia);

    if (novoVoo == NULL) {
        printf("Erro ao criar voo!\n");
        return;
    }

    aeroportoOrigem->voos =
        adicionaAresta(aeroportoOrigem->voos,
                       novoVoo);

    printf("\nVoo cadastrado com sucesso!\n");
}

void removeVoo(Grafo* grf) {
	
	char origem[4], destino[4];
	
	printf("Digite o codigo do aeroporto da origem do voo:");
	scanf("%3s", origem);
	
	printf("Digite o codigo do aeroporto de destino:");
	scanf("%3s", destino);

    Linha* aeroportoOrigem = buscaVertice(grf->raiz, origem);

    if (aeroportoOrigem == NULL) {
        printf("Aeroporto nao encontrado!\n");
        return;
    }

    if (buscaAresta(aeroportoOrigem->voos, destino) == NULL) {
        printf("Voo nao encontrado!\n");
        return;
    }

    aeroportoOrigem->voos = apagaVoo(aeroportoOrigem->voos, destino);
    printf("Voo removido com sucesso!\n");
}

void listarVoosAux(NoDist* raiz, Grafo* grf) {

    if (raiz == NULL)
        return;

    listarVoosAux(raiz->esq, grf);

    Linha* destino = buscaVertice(grf->raiz, raiz->destino);

    if (destino != NULL) {
        printf("Destino: %s (%s) - Distancia: %d km\n",
               destino->nome,
               destino->codigo,
               raiz->distancia);
    }

    listarVoosAux(raiz->dir, grf);
}

void listarVoos(Grafo* grf) {
	
    char codigo[4];

    printf("Codigo do aeroporto de origem: ");
    scanf("%3s", codigo);

    Linha* aeroporto =
        buscaVertice(grf->raiz, codigo);

    if (aeroporto == NULL) {
        printf("Aeroporto nao encontrado!\n");
        return;
    }

    if (aeroporto->voos == NULL) {
        printf("Nao existem voos saindo deste aeroporto.\n");
        return;
    }

    printf("\nVoos saindo de %s (%s)\n", aeroporto->nome, aeroporto->codigo);
    printf("---------------------------------\n");

    listarVoosAux(aeroporto->voos, grf);
}

void limparVisitados(Linha* raiz) {

    if (raiz == NULL)
        return;

    limparVisitados(raiz->esq);

    raiz->visitado = 0;

    limparVisitados(raiz->dir);
}

void dfs(Grafo* grf, Linha* atual, char* destino, char caminho[][4], int nivel, int* encontrou) {  //depth first search
    if (atual == NULL)														//ideia: seguir o caminho até o fim
        return;																//antes de testar o outro

    atual->visitado = 1;

	strcpy(caminho[nivel], atual->codigo);

    if (strcmp(atual->codigo, destino) == 0) {
    	*encontrou = 1;
		int i;
	    for (i = 0; i <= nivel; i++) {
	        printf("%s", caminho[i]);
	        if (i < nivel)
	            printf(" -> ");
	    }
	    printf("\n");
	
	    atual->visitado = 0;
	    return;
	}
    
    percorreVoos(grf, atual->voos, destino, caminho, nivel, encontrou);

    atual->visitado = 0;
}

void percorreVoos(Grafo* grf, NoDist* voo, char* destino, char caminho[][4], int nivel, int* encontrou) {
    if (voo == NULL)
        return;

    percorreVoos(grf, voo->esq, destino, caminho, nivel, encontrou);

    Linha* prox = buscaVertice(grf->raiz, voo->destino);

    if (prox != NULL && !prox->visitado) {
        dfs(grf, prox, destino, caminho, nivel+1, encontrou);
    }

    percorreVoos(grf, voo->dir, destino, caminho, nivel, encontrou);
}

void listarTrajetos(Grafo* grf) {
    char origem[4];
    char destino[4];

    printf("Origem: ");
    scanf("%3s", origem);

    printf("Destino: ");
    scanf("%3s", destino);

    Linha* inicio = buscaVertice(grf->raiz, origem);
    
    if (inicio == NULL) {
        printf("Aeroporto de origem nao encontrado!\n");
        return;
    }
    
    Linha* fim = buscaVertice(grf->raiz, destino);

	if (fim == NULL) {
    	printf("Aeroporto de destino nao encontrado!\n");
    	return;
	}

    limparVisitados(grf->raiz);

    char caminho[100][4] = {0};
	int encontrou = 0;
	
    dfs(grf, inicio, destino, caminho, 0, &encontrou);
    if (!encontrou) {
    	printf("\nNao ha voos diretos ou indiretos para este aeroporto.\n");
	}
}

Grafo* setupPronto(Grafo* grf) {
	printf("Carregando setup\n\n Criando Aeroportos.\n");
	
	Linha* bsb = criaVertice("Brasilia", "BSB");
	grf->raiz = adicionaVertice(grf->raiz, bsb);
	
	Linha* cnf = criaVertice("Belo Horizonte", "CNF");
	grf->raiz = adicionaVertice(grf->raiz, cnf);
	
	Linha* gig = criaVertice("Rio de Janeiro", "GIG");
	grf->raiz = adicionaVertice(grf->raiz, gig);
	
	Linha* gru = criaVertice("Guarulhos", "GRU");
	grf->raiz = adicionaVertice(grf->raiz, gru);
	
	Linha* ssa = criaVertice("Salvador", "SSA");
	grf->raiz = adicionaVertice(grf->raiz, ssa);
	
	printf("Aeroportos de base criados.\n Criando voos.\n");
	
	NoDist* nova = criaAresta("SSA", 107);
	bsb->voos = adicionaAresta(bsb->voos, nova);    //brasilia
	
	NoDist* nova1 = criaAresta("GIG", 555);
	cnf->voos = adicionaAresta(cnf->voos, nova1);   //belo horizonte
	
	NoDist* nova2 = criaAresta("GRU", 101);
	cnf->voos = adicionaAresta(cnf->voos, nova2);
	
	NoDist* nova3 = criaAresta("SSA", 214);
	cnf->voos = adicionaAresta(cnf->voos, nova3);
	
	NoDist* nova4 = criaAresta("CNF", 554);
	gig->voos = adicionaAresta(gig->voos, nova4);   // rio de janeiro
	
	NoDist* nova5 = criaAresta("GRU", 90);
	gig->voos = adicionaAresta(gig->voos, nova5);
	
	NoDist* nova6 = criaAresta("BSB", 50);
	gru->voos = adicionaAresta(gru->voos, nova6);   //guarulhos
	
	NoDist* nova7 = criaAresta("CNF", 102);
	gru->voos = adicionaAresta(gru->voos, nova7);
	
	NoDist* nova8 = criaAresta("GIG", 89);
	gru->voos = adicionaAresta(gru->voos, nova8);
	
	NoDist* nova9 = criaAresta("CNF", 215);			//salvador
	ssa->voos = adicionaAresta(ssa->voos, nova9);
	
	printf("Voos criados.\n\n");
	
	grf->numVertices += 5;
	return grf;
}

