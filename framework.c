#include "framework.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void *item(Colecao *c, int i) {
    return c->dados + (size_t) i * c->tamanho;
}

static int id(Colecao *c, int i) {
    return c->chave(item(c, i));
}

static unsigned h(int k) {
    return (unsigned) k % HASH;
}

/* Enderecamento aberto com sondagem linear; -1 indica vaga. */
static void indexar(Colecao *c, int i) {
    unsigned p = h(id(c, i));
    while (c->hash[p] != -1) {
        p = (p + 1) % HASH;
    }
    c->hash[p] = i;
    c->arvore[i] = (No){i, -1, -1};
    int *r = &c->raiz;
    while (*r != -1) {
        No *n = &c->arvore[*r];
        r = id(c, i) < id(c, n->pos) ? &n->esq : &n->dir;
    }
    *r = i;
}

static void reconstruir(Colecao *c) {
    for (int i = 0; i < HASH; i++) {
        c->hash[i] = -1;
    }
    c->raiz = -1;
    for (int i = 0; i < c->n; i++) {
        indexar(c, i);
    }
}

int iniciar(Colecao *c, size_t t, Chave k) {
    memset(c, 0, sizeof * c);
    c->tamanho = t;
    c->chave = k;
    c->dados = calloc(MAX, t);
    reconstruir(c);
    return c->dados != NULL;
}

void liberar(Colecao *c) {
    free(c->dados);
    c->dados = NULL;
}

int buscar_hash(Colecao *c, int k) {
    unsigned p = h(k);
    for (int j = 0; j < HASH; j++, p = (p + 1) % HASH) {
        int i = c->hash[p];
        if (i < 0) {
            return -1;
        }
        if (id(c, i) == k) {
            return i;
        }
    }
    return -1;
}

int buscar_arvore(Colecao *c, int k) {
    int r = c->raiz;
    while (r != -1) {
        int v = id(c, r);
        if (v == k) {
            return r;
        }
        r = k < v ? c->arvore[r].esq : c->arvore[r].dir;
    }
    return -1;
}

int inserir(Colecao *c, const void *v) {
    if (c->n == MAX || buscar_hash(c, c->chave(v)) >= 0) {
        return 0;
    }
    memcpy(item(c, c->n), v, c->tamanho);
    indexar(c, c->n++);
    return 1;
}

int atualizar(Colecao *c, int k, const void *v) {
    int i = buscar_hash(c, k);
    if (i < 0 || c->chave(v) != k) {
        return 0;
    }
    memcpy(item(c, i), v, c->tamanho);
    return 1;
}

/* Compacta registros e matriz de adjacencia, depois refaz os indices. */
int excluir(Colecao *c, int k) {
    int p = buscar_hash(c, k);
    if (p < 0) {
        return 0;
    }
    int n = c->n;
    memmove(item(c, p), item(c, p + 1), (size_t)(n - p - 1) * c->tamanho);
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1; j++) {
            c->grafo[i][j] = c->grafo[i + (i >= p)][j + (j >= p)];
        }
    }
    c->n--;
    for (int i = 0; i < MAX; i++) {
        c->grafo[c->n][i] = c->grafo[i][c->n] = 0;
    }
    reconstruir(c);
    return 1;
}

/* Quick Sort sobre indices, sem mover os registros nem invalidar o grafo. */
static int comparar(Colecao *c, int a, int b, Comparador cmp) {
    if (cmp) {
        return cmp(item(c, a), item(c, b));
    }
    int x = id(c, a), y = id(c, b);
    return (x > y) - (x < y);
}

static void quick(Colecao *c, int *v, int l, int r, Comparador cmp) {
    if (l >= r) {
        return;
    }
    int i = l, j = r, p = v[l + (r - l) / 2];
    while (i <= j) {
        while (comparar(c, v[i], p, cmp) < 0) {
            i++;
        }
        while (comparar(c, v[j], p, cmp) > 0) {
            j--;
        }
        if (i <= j) {
            int t = v[i];
            v[i++] = v[j];
            v[j--] = t;
        }
    }
    if (l < j) {
        quick(c, v, l, j, cmp);
    }
    if (i < r) {
        quick(c, v, i, r, cmp);
    }
}

void ordenar(Colecao *c, int *v, Comparador cmp) {
    for (int i = 0; i < c->n; i++) {
        v[i] = i;
    }
    quick(c, v, 0, c->n - 1, cmp);
}

int buscar_binaria(Colecao *c, int k) {
    int v[MAX];
    ordenar(c, v, NULL);
    int l = 0, r = c->n - 1;
    while (l <= r) {
        int m = l + (r - l) / 2, x = id(c, v[m]);
        if (x == k) {
            return v[m];
        }
        if (x < k) {
            l = m + 1;
        }
        else {
            r = m - 1;
        }
    }
    return -1;
}

/* Grafo nao direcionado: matriz simetrica, sem lacos. */
int relacionar(Colecao *c, int a, int b) {
    int i = buscar_hash(c, a), j = buscar_hash(c, b);
    if (i < 0 || j < 0 || i == j) {
        return 0;
    }
    c->grafo[i][j] = c->grafo[j][i] = 1;
    return 1;
}

int salvar(Colecao *c, const char *nome) {
    FILE *f = fopen(nome, "wb");
    if (!f) {
        return 0;
    }
    int ok = fwrite(&c->n, sizeof(int), 1, f) == 1 &&
        fwrite(c->dados, c->tamanho, c->n, f) == (size_t) c->n &&
        fwrite(c->grafo, 1, sizeof c->grafo, f) == sizeof c->grafo;
    return fclose(f) == 0 && ok;
}

int carregar(Colecao *c, const char *nome) {
    FILE *f = fopen(nome, "rb");
    if (!f) {
        return 0;
    }
    Colecao temp;
    if (!iniciar(&temp, c->tamanho, c->chave)) {
        fclose(f);
        return -1;
    }
    int n;
    int ok = fread(&n, sizeof n, 1, f) == 1 &&
        n >= 0 &&
        n <= MAX &&
        fread(temp.dados, temp.tamanho, n, f) == (size_t) n &&
        fread(temp.grafo, 1, sizeof temp.grafo, f) == sizeof temp.grafo;
    fclose(f);
    if (!ok) {
        liberar(&temp);
        return -1;
    }
    temp.n = n;
    for (int i = 0; i < n; i++) {
        if (buscar_hash(&temp, id(&temp, i)) >= 0) {
            liberar(&temp);
            return -1;
        }
        indexar(&temp, i);
    }
    liberar(c);
    *c = temp;
    return 1;
}
