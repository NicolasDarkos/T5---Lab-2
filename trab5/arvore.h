#ifndef ARVORE_H
#define ARVORE_H

#include <stdio.h>
#include <stdlib.h>

#include "curso.h"

typedef struct no
{
    Curso *curso;
    struct no *esq;
    struct no *dir;
    struct no *pai;
} No;

typedef struct arvore
{
    No *raiz;
} Arvore;

Arvore *criarArvore(void);

int arvoreVazia(Arvore *arvore);

int inserirCurso(Arvore *arvore, Curso *curso);

Curso *buscarCurso(Arvore *arvore, int codigo);

int removerCurso(Arvore *arvore, int codigo);

void imprimirCursos(Arvore *arvore);

void imprimirVinculos(Arvore *arvore);

void liberarArvore(Arvore *arvore);

#endif