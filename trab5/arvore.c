#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

typedef struct no No;

struct no {
    Curso* curso;
    No* esq;
    No* dir;
};

struct arvore {
    No* raiz;
};

/* ---------- funcoes internas (recursivas) ---------- */

static No* no_cria(Curso* curso)
{
    No* no = (No*) malloc(sizeof(No));
    if (no == NULL)
        return NULL;
    no->curso = curso;
    no->esq = NULL;
    no->dir = NULL;
    return no;
}

/* Retorna a (possivelmente nova) raiz da subarvore. *status recebe 1, 0 ou -1. */
static No* insere_no(No* no, Curso* curso, int* status)
{
    if (no == NULL) {
        No* novo = no_cria(curso);
        *status = (novo == NULL) ? -1 : 1;
        return novo;
    }
    if (curso->codigo < no->curso->codigo)
        no->esq = insere_no(no->esq, curso, status);
    else if (curso->codigo > no->curso->codigo)
        no->dir = insere_no(no->dir, curso, status);
    else
        *status = 0; /* codigo repetido */
    return no;
}

static Curso* busca_no(const No* no, int codigo)
{
    if (no == NULL)
        return NULL;
    if (codigo < no->curso->codigo)
        return busca_no(no->esq, codigo);
    if (codigo > no->curso->codigo)
        return busca_no(no->dir, codigo);
    return no->curso;
}

/* Remocao de ABB. Retorna a nova raiz da subarvore (resolve a remocao da raiz). */
static No* remove_no(No* no, int codigo, int* removido)
{
    if (no == NULL)
        return NULL;

    if (codigo < no->curso->codigo) {
        no->esq = remove_no(no->esq, codigo, removido);
    } else if (codigo > no->curso->codigo) {
        no->dir = remove_no(no->dir, codigo, removido);
    } else {
        *removido = 1;

        if (no->esq == NULL) {            /* sem filhos ou so filho da direita */
            No* filho = no->dir;
            curso_libera(no->curso);
            free(no);
            return filho;
        }
        if (no->dir == NULL) {            /* so filho da esquerda */
            No* filho = no->esq;
            curso_libera(no->curso);
            free(no);
            return filho;
        }

        /* dois filhos: troca com o sucessor (menor da subarvore direita)
           e remove o sucessor, que tem no maximo um filho */
        {
            No* suc = no->dir;
            Curso* tmp;
            while (suc->esq != NULL)
                suc = suc->esq;
            tmp = no->curso;
            no->curso = suc->curso;
            suc->curso = tmp;
            no->dir = remove_no(no->dir, codigo, removido);
        }
    }
    return no;
}

static void imprime_no(const No* no)
{
    if (no == NULL)
        return;
    imprime_no(no->esq);
    curso_imprime(no->curso);
    imprime_no(no->dir);
}

static void imprime_vinculos_no(const No* no)
{
    if (no == NULL)
        return;
    imprime_vinculos_no(no->esq);
    lista_imprime_vinculos(no->curso->alunos, no->curso->nome, no->curso->centro);
    imprime_vinculos_no(no->dir);
}

static void libera_no(No* no)
{
    if (no == NULL)
        return;
    libera_no(no->esq);
    libera_no(no->dir);
    curso_libera(no->curso);
    free(no);
}

/* ---------- funcoes exportadas ---------- */

Arvore* arv_cria(void)
{
    Arvore* arv = (Arvore*) malloc(sizeof(Arvore));
    if (arv == NULL)
        return NULL;
    arv->raiz = NULL;
    return arv;
}

int arv_vazia(const Arvore* arv)
{
    return arv->raiz == NULL;
}

int arv_insere(Arvore* arv, Curso* curso)
{
    int status = 0;
    arv->raiz = insere_no(arv->raiz, curso, &status);
    return status;
}

Curso* arv_busca(const Arvore* arv, int codigo)
{
    return busca_no(arv->raiz, codigo);
}

int arv_remove(Arvore* arv, int codigo)
{
    int removido = 0;
    arv->raiz = remove_no(arv->raiz, codigo, &removido);
    return removido;
}

void arv_imprime(const Arvore* arv)
{
    imprime_no(arv->raiz);
}

void arv_imprime_vinculos(const Arvore* arv)
{
    imprime_vinculos_no(arv->raiz);
}

void arv_libera(Arvore* arv)
{
    if (arv == NULL)
        return;
    libera_no(arv->raiz);
    free(arv);
}