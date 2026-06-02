#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"

Grafo* novoGrafo() {
	Grafo* grf = (Grafo*) malloc (sizeof(Grafo));
	
	if (grf != NULL) {
		grf->numVertices = 0;
		grf->raiz = NULL;
		return grf;
	}
	return NULL;
}

//vertices
Linha* buscaVertice(Linha* raiz, char* codigo) {

    if (raiz == NULL)
        return NULL;

    int comp = strcmp(codigo, raiz->codigo);

    if (comp == 0)
        return raiz;

    if (comp < 0)
        return buscaVertice(raiz->esq, codigo);

    return buscaVertice(raiz->dir, codigo);
}

Linha* adicionaVertice(Linha* raiz, Linha* novo) {
	if (raiz == NULL)  //achou lugar para colocar
		return novo;
		
	int comp = strcmp(novo->codigo, raiz->codigo);
	
	if (comp > 0)
		raiz->dir = adicionaVertice(raiz->dir, novo);
	else if (comp < 0)
		raiz->esq = adicionaVertice(raiz->esq, novo);
	else 
		printf("Este aeroporto ja existe!\n");
		
	return raiz;
}

Linha* criaVertice(char* nome, char* codigo) {
	
	Linha* novo = (Linha*) malloc (sizeof(Linha));
	
	if (novo != NULL) {
		strcpy(novo->nome, nome);      //nome e código são strings (arrays de char),
		strcpy(novo->codigo, codigo);  //então são passados por strcpy (string copy)
		novo->voos = NULL;
		novo->visitado = 0;
		novo->esq = NULL;
		novo->dir = NULL;
		return novo;
		
	} else {
		return NULL;
	}
}

//arestas
NoDist* buscaAresta(NoDist* raiz, char* destino) {

    if (raiz == NULL)
        return NULL;

    int comp = strcmp(destino, raiz->destino);

    if (comp == 0)
        return raiz;
        
    if (comp < 0)
        return buscaAresta(raiz->esq, destino);

    return buscaAresta(raiz->dir, destino);
}

NoDist* adicionaAresta(NoDist* raiz, NoDist* novo) {

    if (raiz == NULL)
        return novo;
        
    int comp = strcmp(raiz->destino, novo->destino);

    if (comp < 0)
	    raiz->esq = adicionaAresta(raiz->esq, novo);
	
	else if (comp > 0)
	    raiz->dir = adicionaAresta(raiz->dir, novo);
	
	else
	    printf("Aresta ja existe!\n");
	
	return raiz;
}

NoDist* criaAresta(char* dest, int dist) {
	
	NoDist* novo = (NoDist*) malloc (sizeof(NoDist));
	
	if (novo != NULL) {
		
		strcpy(novo->destino, dest);
		novo->distancia = dist;
		novo->esq = NULL;
		novo->dir = NULL;		
		return novo;
		
	} else {
		return NULL;
	}
}

NoDist* menorNo(NoDist* raiz) {

    if (raiz == NULL)
        return NULL;

    if (raiz->esq == NULL)
        return raiz;

    return menorNo(raiz->esq);
}

NoDist* apagaVoo(NoDist* raiz, char* codigo) {

    if (raiz == NULL)
        return NULL;

    int comp = strcmp(codigo, raiz->destino);

    if (comp < 0) {
        raiz->esq = apagaVoo(raiz->esq, codigo);
    }

    else if (comp > 0) {
        raiz->dir = apagaVoo(raiz->dir, codigo);
    }

    else {

        // Caso 1: folha
        if (raiz->esq == NULL && raiz->dir == NULL) {
            free(raiz);
            return NULL;
        }

        // Caso 2.1: filho direito
        if (raiz->esq == NULL) {
            NoDist* aux = raiz->dir;
            free(raiz);
            return aux;
        }

        // Caso 2.2: filho esquerdo
        if (raiz->dir == NULL) {
            NoDist* aux = raiz->esq;
            free(raiz);
            return aux;
        }

        // Caso 3: dois filhos
        NoDist* sucessor = menorNo(raiz->dir);

        strcpy(raiz->destino, sucessor->destino);
        raiz->distancia = sucessor->distancia;

        raiz->dir = apagaVoo(raiz->dir, sucessor->destino);
    }

    return raiz;
}

