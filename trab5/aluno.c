#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"

struct aluno {
    int matricula;
    char nome[TAM_NOME_ALUNO];
    int ano_ingresso;
    Aluno* prox;
};

struct lista_alunos {
    Aluno* primeiro;
    int qtd;
};

ListaAlunos* lista_cria(void)
{
    ListaAlunos* lista = (ListaAlunos*) malloc(sizeof(ListaAlunos));
    if (lista == NULL)
        return NULL;
    lista->primeiro = NULL;
    lista->qtd = 0;
    return lista;
}

int lista_insere(ListaAlunos* lista, int matricula, const char* nome, int ano_ingresso)
{
    Aluno* ant = NULL;
    Aluno* atual = lista->primeiro;
    Aluno* novo;

    /* procura a posicao: primeiro nó com matricula >= a nova */
    while (atual != NULL && atual->matricula < matricula) {
        ant = atual;
        atual = atual->prox;
    }

    if (atual != NULL && atual->matricula == matricula)
        return 0; /* duplicado */

    novo = (Aluno*) malloc(sizeof(Aluno));
    if (novo == NULL)
        return -1;

    novo->matricula = matricula;
    strncpy(novo->nome, nome, TAM_NOME_ALUNO - 1);
    novo->nome[TAM_NOME_ALUNO - 1] = '\0';
    novo->ano_ingresso = ano_ingresso;
    novo->prox = atual;

    if (ant == NULL)
        lista->primeiro = novo;
    else
        ant->prox = novo;

    lista->qtd++;
    return 1;
}

int lista_remove(ListaAlunos* lista, int matricula)
{
    Aluno* ant = NULL;
    Aluno* atual = lista->primeiro;

    while (atual != NULL && atual->matricula < matricula) {
        ant = atual;
        atual = atual->prox;
    }

    if (atual == NULL || atual->matricula != matricula)
        return 0;

    if (ant == NULL)
        lista->primeiro = atual->prox;
    else
        ant->prox = atual->prox;

    free(atual);
    lista->qtd--;
    return 1;
}

int lista_vazia(const ListaAlunos* lista)
{
    return lista->primeiro == NULL;
}

void lista_imprime(const ListaAlunos* lista)
{
    const Aluno* p;
    for (p = lista->primeiro; p != NULL; p = p->prox)
        printf("   Matricula: %d | Nome: %s | Ingresso: %d\n",
               p->matricula, p->nome, p->ano_ingresso);
}

void lista_imprime_vinculos(const ListaAlunos* lista, const char* nome_curso, const char* centro)
{
    const Aluno* p;
    for (p = lista->primeiro; p != NULL; p = p->prox)
        printf("Matricula: %d | Aluno: %s | Curso: %s | Centro: %s\n",
               p->matricula, p->nome, nome_curso, centro);
}

void lista_libera(ListaAlunos* lista)
{
    Aluno* p;
    Aluno* prox;
    if (lista == NULL)
        return;
    p = lista->primeiro;
    while (p != NULL) {
        prox = p->prox;
        free(p);
        p = prox;
    }
    free(lista);
}