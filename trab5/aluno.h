#ifndef ALUNO_H
#define ALUNO_H

#define TAM_NOME_ALUNO 100

/* No da lista encadeada de alunos (ordenada por matricula) */
typedef struct aluno Aluno;

/* Cabeca da lista de alunos */
typedef struct lista_alunos ListaAlunos;

/* Cria uma lista vazia (alocada dinamicamente). Retorna NULL se faltar memoria. */
ListaAlunos* lista_cria(void);

/* Insere o aluno mantendo a lista ordenada pela matricula.
   Retorna: 1 = inserido, 0 = matricula ja existe, -1 = erro de memoria */
int lista_insere(ListaAlunos* lista, int matricula, const char* nome, int ano_ingresso);

/* Remove o aluno com a matricula informada. Retorna 1 se removeu, 0 se nao achou. */
int lista_remove(ListaAlunos* lista, int matricula);

/* Retorna 1 se a lista nao tem alunos */
int lista_vazia(const ListaAlunos* lista);

/* Imprime todos os alunos (ordem crescente de matricula) */
void lista_imprime(const ListaAlunos* lista);

/* Imprime cada aluno no formato de vinculo: matricula, nome, curso, centro */
void lista_imprime_vinculos(const ListaAlunos* lista, const char* nome_curso, const char* centro);

/* Libera a lista e todos os seus nos */
void lista_libera(ListaAlunos* lista);

#endif