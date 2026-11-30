#ifndef FRAMEWORK_H
#define FRAMEWORK_H
#include <stddef.h>

#define MAX 200
#define HASH 211
/* Colecao generica: registros com chave inteira unica e tamanho fixo. */
typedef int(*Chave)(const void *);
typedef int(*Comparador)(const void *, const void *);
typedef struct {
    int pos, esq, dir;
} No;

typedef struct {
    unsigned char *dados;
    size_t tamanho;
    int n, raiz;
    Chave chave;
    int hash[HASH];
    No arvore[MAX];
    unsigned char grafo[MAX][MAX];
} Colecao;

/* Gerenciamento da coleção */
    int iniciar(Colecao *c, size_t tamanho, Chave chave);
    void liberar(Colecao *c);
    void *item(Colecao *c, int indice);

/* Operações de gerenciamento dos registros */
    int inserir(Colecao *c, const void *registro);
    int atualizar(Colecao *c, int codigo, const void *registro);
    int excluir(Colecao *c, int codigo);

/* Algoritmos de busca */
    int buscar_hash(Colecao *c, int codigo);
    int buscar_arvore(Colecao *c, int codigo);
    int buscar_binaria(Colecao *c, int codigo);

/* Ordenação */
    void ordenar(Colecao *c, int *indices, Comparador comparar);

/* Relacionamento entre registros */
    int relacionar(Colecao *c, int codigo1, int codigo2);

/* Persistência dos dados */
    int salvar(Colecao *c, const char *arquivo);
    int carregar(Colecao *c, const char *arquivo);
    #endif // FRAMEWORK_H
