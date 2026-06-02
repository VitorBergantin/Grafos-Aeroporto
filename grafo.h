#ifndef GRAFO_H
#define GRAFO_H

typedef enum{
	false,
	true
} Boolean;

typedef struct NoDist {   //junção dos aeroportos
	char destino[4];	  //char da linha de destino
	int distancia;
	struct NoDist* dir;
	struct NoDist* esq;
} NoDist;

typedef struct Linha{   //aeroporto****
	char codigo[4];
	char nome[100];
	int visitado;
	NoDist* voos;      // vai apontar para a árvore de voos do aeroporto especifico
	struct Linha* esq;        // árvore dos aeroportos para busca facilitada
	struct Linha* dir;
} Linha;

typedef struct {
	int numVertices;
	Linha* raiz;    //aponta para aeroportos
} Grafo;

Grafo* novoGrafo();

Linha* buscaVertice(Linha* raiz, char* codigo);

Linha* adicionaVertice(Linha* raiz, Linha* novo);

Linha* criaVertice(char* nome, char* codigo);

NoDist* buscaAresta(NoDist* raiz, char* destino);

NoDist* adicionaAresta(NoDist* raiz, NoDist* novo);

NoDist* criaAresta(char* dest, int dist);

NoDist* apagaVoo(NoDist* raiz, char* codigo);

#endif
