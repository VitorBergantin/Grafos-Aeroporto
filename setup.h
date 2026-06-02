#ifndef SETUP_H
#define SETUP_H
#include "grafo.h"

void menu();

void novoAeroporto(Grafo* grf);

void novoVoo(Grafo* grf);

void removeVoo(Grafo* grf);

void listarVoosAux(NoDist* raiz, Grafo* grf);

void listarVoos(Grafo* grf);

void limparVisitados(Linha* raiz);

void dfs(Grafo* grf, Linha* atual, char* destino, char caminho[][4], int nivel, int* encontrou);

void percorreVoos(Grafo* grf, NoDist* voo, char* destino, char caminho[][4], int nivel, int* encontrou);

void listarTrajetos(Grafo* grf);

Grafo* setupPronto(Grafo* grf);

#endif
