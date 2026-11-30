# Framework de coleções — Biblioteca

Implementação em C11, sem dependências externas. O núcleo genérico recebe tamanho do registro, função de chave e comparador. A biblioteca é uma aplicação de exemplo.

## Executar
No Code::Blocks, crie um projeto Console application em C e adicione main.c, framework.c e framework.h. Não adicione testes.c ao mesmo alvo, pois contém outro main. Compile e execute (F9).

No terminal com GCC: `gcc -std=c11 -Wall -Wextra main.c framework.c -o biblioteca` e execute `./biblioteca` (Windows: `biblioteca.exe`).

Testes: `gcc -std=c11 -Wall -Wextra testes.c framework.c -o testes` e execute o binário. O arquivo resultados.txt contém a saída real dos testes.

O arquivo biblioteca.dat é criado ao salvar alterações. IDs positivos e imutáveis. Limite de 200 registros; grafo não direcionado. Arquivo binário local, não portável entre formatos de estruturas diferentes. Não editar manualmente. A busca binária ordena um vetor auxiliar antes de buscar. A ordenação textual usa strcmp (sensível a maiúsculas e bytes). A BST não é balanceada.

## Publicação
Crie um repositório no GitHub e envie os arquivos fonte, README e resultados.txt. Copie a URL para o relatório. Não envie dados pessoais nem executáveis.
