#include "framework.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char nome[30];
} Registro;

int chave(const void *p) {
    return ((const Registro *) p)->id;
}

int cmp(const void *a, const void *b) {
    return strcmp(((const Registro *) a)->nome,
                  ((const Registro *) b)->nome);
}

int main(void) {
    Colecao c, d;

    Registro a = {1, "Z"};
    Registro b = {212, "A"};
    Registro e = {3, "M"};

    int v[MAX];

    assert(iniciar(&c, sizeof(Registro), chave));

    assert(inserir(&c, &a));
    assert(inserir(&c, &b));
    assert(inserir(&c, &e));
    assert(!inserir(&c, &a));

    puts("OK: insercao e duplicidade");


    assert(buscar_hash(&c, 212) == 1);
    assert(buscar_arvore(&c, 212) == 1);
    assert(buscar_binaria(&c, 212) == 1);

    assert(buscar_hash(&c, 99) == -1);
    assert(buscar_arvore(&c, 99) == -1);
    assert(buscar_binaria(&c, 99) == -1);

    puts("OK: tres buscas e colisao hash");


    ordenar(&c, v, cmp);

    assert(v[0] == 1);
    assert(v[1] == 2);
    assert(v[2] == 0);

    ordenar(&c, v, NULL);

    assert(v[0] == 0);
    assert(v[1] == 2);
    assert(v[2] == 1);

    puts("OK: ordenacao");


    strcpy(b.nome, "B");

    assert(atualizar(&c, 212, &b));
    assert(!strcmp(((Registro *) item(&c, 1))->nome, "B"));

    assert(relacionar(&c, 1, 3));
    assert(relacionar(&c, 212, 3));
    assert(!relacionar(&c, 1, 1));

    assert(excluir(&c, 1));

    assert(c.n == 2);
    assert(buscar_hash(&c, 1) == -1);
    assert(c.grafo[0][1]);
    assert(c.grafo[1][0]);

    puts("OK: atualizacao, grafo e exclusao");


    assert(salvar(&c, "teste.dat"));
    assert(iniciar(&d, sizeof(Registro), chave));
    assert(carregar(&d, "teste.dat") == 1);

    assert(d.n == 2);
    assert(d.grafo[0][1]);
    assert(buscar_hash(&d, 212) == 0);

    puts("OK: persistencia e reutilizacao com outro tipo");


    remove("teste.dat");

    liberar(&c);
    liberar(&d);

    return 0;
}
