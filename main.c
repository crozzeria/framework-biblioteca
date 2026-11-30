#include "framework.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

typedef struct {
    int id;
    char titulo[100], autor[100], categoria[50];
    int ano;
} Livro;

static int chave(const void *p) {
    return ((const Livro *) p)->id;
}

static int titulo(const void *a, const void *b) {
    return strcmp(((const Livro *) a)->titulo, ((const Livro *) b)->titulo);
}

static void ler(const char *msg, char *s, int n) {
    for (;;) {
        printf("%s", msg);
        if (!fgets(s, n, stdin)) {
            exit(0);
        }
        if (strchr(s, '\n')) {
            s[strcspn(s, "\n")] = 0;
            if (*s) {
                return;
            }
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
        puts("Entrada vazia ou longa demais.");
    }
}

static int numero(const char *msg, int min, int max) {
    char s[80], *e;
    for (;;) {
        ler(msg, s, sizeof s);
        errno = 0;
        long v = strtol(s, &e, 10);
        if (!errno && *e == 0 && v >= min && v <= max) {
            return (int) v;
        }
        puts("Numero invalido.");
    }
}

static void mostrar(Colecao *c, int i) {
    if (i < 0) {
        puts("Livro nao encontrado.");
        return;
    }
    Livro *l = item(c, i);
    printf("%d | %s | %s | %s | %d\n", l->id, l->titulo, l->autor, l->categoria, l->ano);
}

static Livro ler_livro(int id) {
    Livro l = {0};
    l.id = id;
    ler("Titulo: ", l.titulo, sizeof l.titulo);
    ler("Autor: ", l.autor, sizeof l.autor);
    ler("Categoria: ", l.categoria, sizeof l.categoria);
    l.ano = numero("Ano: ", 1, 9999);
    return l;
}

int main(void) {
    Colecao c;
    if (!iniciar(&c, sizeof(Livro), chave)) {
        return 1;
    }
    if (carregar(&c, "biblioteca.dat") < 0) {
        puts("Arquivo invalido.");
        liberar(&c);
        return 1;
    }
    for (;;) {
        puts("\n=== BIBLIOTECA ===\n1 Cadastrar\n2 Atualizar\n3 Excluir\n4 Buscar Hash\n5 Buscar BST\n6 Busca binaria\n7 Listar por titulo\n8 Listar por codigo\n9 Relacionar livros\n10 Exibir relacionados\n0 Sair");
        int op = numero("Opcao: ", 0, 10), k, i, v[MAX], ok = 0;
        if (!op) {
            break;
        }
        if (op <= 6 || op >= 9) {
            k = numero("Codigo: ", 1, INT_MAX);
        }
        switch (op) {
            case 1:
                if (buscar_hash(&c, k) >= 0) {
                    puts("Codigo duplicado.");
                    break;
                }
                if (c.n == MAX) {
                    puts("Colecao cheia.");
                    break;
                }
                {
                    Livro l = ler_livro(k);
                    ok = inserir(&c, &l);
                }
                break;
            case 2:
                if (buscar_hash(&c, k) < 0) {
                    puts("Livro nao encontrado.");
                    break;
                }
                {
                    Livro l = ler_livro(k);
                    ok = atualizar(&c, k, &l);
                }
                break;
            case 3:
                ok = excluir(&c, k);
                if (!ok) {
                    puts("Livro nao encontrado.");
                }
                break;
            case 4:
                mostrar(&c, buscar_hash(&c, k));
                break;
            case 5:
                mostrar(&c, buscar_arvore(&c, k));
                break;
            case 6:
                mostrar(&c, buscar_binaria(&c, k));
                break;
            case 7:
            case 8:
                ordenar(&c, v, op == 7 ? titulo : NULL);
                if (!c.n) {
                    puts("Colecao vazia.");
                }
                for (i = 0; i < c.n; i++) {
                    mostrar(&c, v[i]);
                }
                break;
            case 9:
                ok = relacionar(&c, k, numero("Codigo relacionado: ", 1, INT_MAX));
                if (!ok) {
                    puts("Relacao invalida.");
                }
                break;
                       case 10:
                i = buscar_hash(&c, k);

                if (i < 0) {
                    puts("Livro nao encontrado.");
                } else {
                    int total = 0;

                    for (int j = 0; j < c.n; j++) {
                        if (c.grafo[i][j]) {
                            mostrar(&c, j);
                            total++;
                        }
                    }

                    if (!total) {
                        puts("Sem relacionados.");
                    }
                }
                break;
        }

        if (ok) {
            puts(salvar(&c, "biblioteca.dat") ?
                 "Operacao concluida." :
                 "Alteracao em memoria; falha ao salvar.");
        }
    }

    liberar(&c);
    return 0;
}
