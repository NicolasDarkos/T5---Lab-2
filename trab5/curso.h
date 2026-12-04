#ifndef CURSO_H
#define CURSO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aluno.h"

#define TAM_NOME_CURSO 100
#define TAM_CENTRO 60

typedef struct curso
{
    int codigo;
    char nome[TAM_NOME_CURSO];
    char centro[TAM_CENTRO];
    ListaAlunos *alunos;
} Curso;

Curso *criarCurso(int codigo, const char *nome, const char *centro);

void liberarCurso(Curso *curso);

#endif