#ifndef ARVORE_H
#define ARVORE_H

#include "curso.h"

/* Arvore binaria de busca de cursos (chave = codigo do curso) */
typedef struct arvore Arvore;

/* Cria arvore vazia. Retorna NULL se faltar memoria. */
Arvore* arv_cria(void);

/* Retorna 1 se a arvore esta vazia */
int arv_vazia(const Arvore* arv);

/* Insere o curso na arvore (a arvore passa a ser dona do ponteiro).
   Retorna: 1 = inserido, 0 = codigo ja existe, -1 = erro de memoria */
int arv_insere(Arvore* arv, Curso* curso);

/* Busca um curso pelo codigo. Retorna NULL se nao existir. */
Curso* arv_busca(const Arvore* arv, int codigo);

/* Remove (e libera) o curso com o codigo informado, incluindo seus alunos.
   Trata os casos: sem filhos, um filho, dois filhos e remocao da raiz.
   Retorna 1 se removeu, 0 se nao encontrou. */
int arv_remove(Arvore* arv, int codigo);

/* Imprime os cursos ordenados pelo codigo (caminhamento em-ordem) */
void arv_imprime(const Arvore* arv);

/* Imprime os vinculos aluno-curso: matricula, aluno, curso e centro */
void arv_imprime_vinculos(const Arvore* arv);

/* Libera a arvore, todos os cursos e todos os alunos */
void arv_libera(Arvore* arv);

#endif