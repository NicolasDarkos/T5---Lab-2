#ifndef ALUNO_H
#define ALUNO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_NOME_ALUNO 100

typedef struct aluno
{
    int matricula;
    char nome[TAM_NOME_ALUNO];
    int anoIngresso;
    struct aluno *prox;
} Aluno;

typedef struct listaAlunos
{
    Aluno *inicio;
    int totalAlunos;
} ListaAlunos;

ListaAlunos *criarListaAlunos(void);

int listaAlunosVazia(ListaAlunos *lista);

int inserirAluno(ListaAlunos *lista, int matricula, const char *nome, int anoIngresso);

int removerAluno(ListaAlunos *lista, int matricula);

void imprimirAlunos(ListaAlunos *lista, const char *nomeCurso);

void imprimirVinculosAlunos(ListaAlunos *lista, const char *nomeCurso, const char *centro);

void liberarListaAlunos(ListaAlunos *lista);

#endif