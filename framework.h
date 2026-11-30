#ifndef FRAMEWORK_H
#define FRAMEWORK_H
#include <stddef.h>
#define MAX 200
#define HASH 211
/* Colecao generica: registros com chave inteira unica e tamanho fixo. */
typedef int (*Chave)(const void *);
typedef int (*Comparador)(const void *, const void *);
typedef struct { int pos, esq, dir; } No;
typedef struct { unsigned char *dados; size_t tamanho; int n, raiz; Chave chave; int hash[HASH]; No arvore[MAX]; unsigned char grafo[MAX][MAX]; } Colecao;
int iniciar(Colecao *, size_t, Chave);
void liberar(Colecao *);
void *item(Colecao *, int);
int inserir(Colecao *, const void *);
int atualizar(Colecao *, int, const void *);
int excluir(Colecao *, int);
int buscar_hash(Colecao *, int);
int buscar_arvore(Colecao *, int);
void ordenar(Colecao *, int *, Comparador);
int buscar_binaria(Colecao *, int);
int relacionar(Colecao *, int, int);
int salvar(Colecao *, const char *);
int carregar(Colecao *, const char *);
#endif
