# Framework de Coleções — Biblioteca

## Sobre o projeto

Framework desenvolvido em linguagem C (C11) para gerenciamento de coleções de dados, utilizando um sistema de biblioteca como aplicação prática.

## Estruturas de dados e algoritmos

- Tabela hash com sondagem linear;
- Árvore binária de busca;
- Quick Sort;
- Busca binária;
- Grafo não direcionado com matriz de adjacência.

## Organização dos arquivos

- main.c: aplicação de gerenciamento da biblioteca.
- framework.c: implementação das funções do framework.
- framework.h: declaração das estruturas e funções.
- testes.c: testes automatizados.
- resultados.txt: resultados dos testes.

## Execução no Code::Blocks

- Criar um projeto Console Application em linguagem C.
- Adicionar os arquivos main.c, framework.c e framework.h.
- Compilar e executar pressionando F9.

## Testes automatizados

- Criar um projeto separado contendo os arquivos testes.c, framework.c e framework.h.
- Compilar e executar pressionando F9.

## Características e limitações

- Capacidade máxima de 200 registros.
- Identificadores positivos e imutáveis.
- Armazenamento local em arquivo binário (biblioteca.dat).
- Árvore binária de busca não balanceada.
- Busca binária precedida pela ordenação de um vetor auxiliar.
- Ordenação textual sensível a maiúsculas e minúsculas.