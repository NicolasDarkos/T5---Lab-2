#ifndef CURSO_H
#define CURSO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aluno.h"

typedef struct curso
{
    int codigo;
    char nome[100];
    char centro[60];
    ListaAlunos *alunos;
} Curso;

Curso *criarCurso(int codigo, const char *nome, const char *centro);

void liberarCurso(Curso *curso);

#endif