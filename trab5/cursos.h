#ifndef CURSO_H
#define CURSO_H

#include "aluno.h"

#define TAM_NOME_CURSO 100
#define TAM_CENTRO 60

/* Dados de um curso de graduacao (conteudo de cada no da arvore) */
typedef struct curso Curso;

struct curso {
    int codigo;                    /* chave da ABB */
    char nome[TAM_NOME_CURSO];
    char centro[TAM_CENTRO];
    ListaAlunos* alunos;           /* lista ordenada por matricula */
};

/* Cria um curso com lista de alunos vazia. Retorna NULL se faltar memoria. */
Curso* curso_cria(int codigo, const char* nome, const char* centro);

/* Libera o curso e sua lista de alunos */
void curso_libera(Curso* curso);

/* Imprime codigo, nome e centro */
void curso_imprime(const Curso* curso);

#endif