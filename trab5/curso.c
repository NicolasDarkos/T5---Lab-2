#include "curso.h"

Curso *criarCurso(int codigo, const char *nome, const char *centro)
{
    Curso *curso = (Curso *)malloc(sizeof(Curso));

    if (curso == NULL)
    {
        printf("[ERRO] Falha na alocacao de memoria para o curso.\n");
        return NULL;
    }

    curso->codigo = codigo;
    strncpy(curso->nome, nome, TAM_NOME_CURSO - 1);
    curso->nome[TAM_NOME_CURSO - 1] = '\0';
    strncpy(curso->centro, centro, TAM_CENTRO - 1);
    curso->centro[TAM_CENTRO - 1] = '\0';

    curso->alunos = criarListaAlunos();

    if (curso->alunos == NULL)
    {
        free(curso);
        return NULL;
    }

    return curso;
}

void liberarCurso(Curso *curso)
{
    if (curso == NULL)
    {
        return;
    }

    liberarListaAlunos(curso->alunos);
    free(curso);
}