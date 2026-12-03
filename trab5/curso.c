#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "curso.h"

Curso* curso_cria(int codigo, const char* nome, const char* centro)
{
    Curso* c = (Curso*) malloc(sizeof(Curso));
    if (c == NULL)
        return NULL;

    c->codigo = codigo;
    strncpy(c->nome, nome, TAM_NOME_CURSO - 1);
    c->nome[TAM_NOME_CURSO - 1] = '\0';
    strncpy(c->centro, centro, TAM_CENTRO - 1);
    c->centro[TAM_CENTRO - 1] = '\0';

    c->alunos = lista_cria();
    if (c->alunos == NULL) {
        free(c);
        return NULL;
    }
    return c;
}

void curso_libera(Curso* curso)
{
    if (curso == NULL)
        return;
    lista_libera(curso->alunos);
    free(curso);
}

void curso_imprime(const Curso* curso)
{
    printf("Codigo: %d | Curso: %s | Centro: %s\n",
           curso->codigo, curso->nome, curso->centro);
}