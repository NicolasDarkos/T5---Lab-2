#include "arvore.h"

static No *criarNo(Curso *curso, No *pai)
{
    No *no = (No *)malloc(sizeof(No));

    if (no == NULL)
    {
        printf("[ERRO] Falha na alocacao de memoria para o no da arvore.\n");
        return NULL;
    }

    no->curso = curso;
    no->esq = NULL;
    no->dir = NULL;
    no->pai = pai;

    return no;
}

static int inserirNo(No *no, Curso *curso)
{
    No *novo;

    if (curso->codigo == no->curso->codigo)
    {
        return 0;
    }

    if (curso->codigo < no->curso->codigo)
    {
        if (no->esq == NULL)
        {
            novo = criarNo(curso, no);

            if (novo == NULL)
            {
                return -1;
            }

            no->esq = novo;
            return 1;
        }

        return inserirNo(no->esq, curso);
    }

    if (no->dir == NULL)
    {
        novo = criarNo(curso, no);

        if (novo == NULL)
        {
            return -1;
        }

        no->dir = novo;
        return 1;
    }

    return inserirNo(no->dir, curso);
}

static Curso *buscarNo(No *no, int codigo)
{
    if (no == NULL)
    {
        return NULL;
    }

    if (codigo == no->curso->codigo)
    {
        return no->curso;
    }

    if (codigo < no->curso->codigo)
    {
        return buscarNo(no->esq, codigo);
    }

    return buscarNo(no->dir, codigo);
}

static No *encontrarMaior(No *no)
{
    if (no->dir == NULL)
    {
        return no;
    }

    return encontrarMaior(no->dir);
}

static No *encontrarMenor(No *no)
{
    if (no->esq == NULL)
    {
        return no;
    }

    return encontrarMenor(no->esq);
}

static void removerNoEncontrado(Arvore *arvore, No *no)
{
    No *substituto;
    Curso *aux;

    if (no->esq == NULL && no->dir == NULL)
    {
        if (no->pai == NULL)
        {
            arvore->raiz = NULL;
        }
        else if (no->pai->esq == no)
        {
            no->pai->esq = NULL;
        }
        else
        {
            no->pai->dir = NULL;
        }

        liberarCurso(no->curso);
        free(no);
        return;
    }

    if (no->esq != NULL)
    {
        substituto = encontrarMaior(no->esq);
    }
    else
    {
        substituto = encontrarMenor(no->dir);
    }

    aux = no->curso;
    no->curso = substituto->curso;
    substituto->curso = aux;

    removerNoEncontrado(arvore, substituto);
}

static int removerNo(Arvore *arvore, No *no, int codigo)
{
    if (no == NULL)
    {
        return 0;
    }

    if (codigo == no->curso->codigo)
    {
        removerNoEncontrado(arvore, no);
        return 1;
    }

    if (codigo < no->curso->codigo)
    {
        return removerNo(arvore, no->esq, codigo);
    }

    return removerNo(arvore, no->dir, codigo);
}

static int contarCursos(No *no)
{
    if (no == NULL)
    {
        return 0;
    }

    return contarCursos(no->esq) + 1 + contarCursos(no->dir);
}

static int contarVinculos(No *no)
{
    if (no == NULL)
    {
        return 0;
    }

    return contarVinculos(no->esq) + no->curso->alunos->totalAlunos + contarVinculos(no->dir);
}

static void imprimirCursosEmOrdem(No *no)
{
    if (no == NULL)
    {
        return;
    }

    imprimirCursosEmOrdem(no->esq);
    printf("| %-6d | %-30.30s | %-20.20s |\n", no->curso->codigo, no->curso->nome, no->curso->centro);
    imprimirCursosEmOrdem(no->dir);
}

static void imprimirVinculosEmOrdem(No *no)
{
    if (no == NULL)
    {
        return;
    }

    imprimirVinculosEmOrdem(no->esq);
    imprimirVinculosAlunos(no->curso->alunos, no->curso->nome, no->curso->centro);
    imprimirVinculosEmOrdem(no->dir);
}

static void liberarNo(No *no)
{
    if (no == NULL)
    {
        return;
    }

    liberarNo(no->esq);
    liberarNo(no->dir);
    liberarCurso(no->curso);
    free(no);
}

Arvore *criarArvore(void)
{
    Arvore *arvore = (Arvore *)malloc(sizeof(Arvore));

    if (arvore == NULL)
    {
        printf("[ERRO] Falha na alocacao de memoria para a arvore de cursos.\n");
        return NULL;
    }

    arvore->raiz = NULL;

    return arvore;
}

int arvoreVazia(Arvore *arvore)
{
    if (arvore == NULL || arvore->raiz == NULL)
    {
        return 1;
    }

    return 0;
}

int inserirCurso(Arvore *arvore, Curso *curso)
{
    No *novo;

    if (arvore == NULL || curso == NULL)
    {
        return -1;
    }

    if (arvore->raiz == NULL)
    {
        novo = criarNo(curso, NULL);

        if (novo == NULL)
        {
            return -1;
        }

        arvore->raiz = novo;
        return 1;
    }

    return inserirNo(arvore->raiz, curso);
}

Curso *buscarCurso(Arvore *arvore, int codigo)
{
    if (arvoreVazia(arvore))
    {
        return NULL;
    }

    return buscarNo(arvore->raiz, codigo);
}

int removerCurso(Arvore *arvore, int codigo)
{
    if (arvoreVazia(arvore))
    {
        return 0;
    }

    return removerNo(arvore, arvore->raiz, codigo);
}

void imprimirCursos(Arvore *arvore)
{
    printf("\n+----------------------------------------------------------------+\n");
    printf("| %-62s |\n", "ARVORE DE CURSOS (ORDEM DE CODIGO)");

    if (arvoreVazia(arvore))
    {
        printf("+----------------------------------------------------------------+\n");
        printf("| %-62s |\n", "Nenhum curso cadastrado.");
        printf("+----------------------------------------------------------------+\n");
    }
    else
    {
        printf("+--------+--------------------------------+----------------------+\n");
        printf("| CODIGO | CURSO                          | CENTRO               |\n");
        printf("+--------+--------------------------------+----------------------+\n");

        imprimirCursosEmOrdem(arvore->raiz);

        printf("+--------+--------------------------------+----------------------+\n");
    }

    printf("| Total de cursos: %-45d |\n", arvoreVazia(arvore) ? 0 : contarCursos(arvore->raiz));
    printf("+----------------------------------------------------------------+\n");
}

void imprimirVinculos(Arvore *arvore)
{
    printf("\n+------------------------------------------------------------------------------+\n");
    printf("| %-76s |\n", "VINCULOS ENTRE ALUNOS E CURSOS");

    if (arvoreVazia(arvore))
    {
        printf("+------------------------------------------------------------------------------+\n");
        printf("| %-76s |\n", "Nenhum curso cadastrado.");
        printf("+------------------------------------------------------------------------------+\n");
    }
    else
    {
        printf("+-----------+--------------------------+--------------------------+------------+\n");
        printf("| MATRICULA | ALUNO                    | CURSO                    | CENTRO     |\n");
        printf("+-----------+--------------------------+--------------------------+------------+\n");

        imprimirVinculosEmOrdem(arvore->raiz);

        printf("+-----------+--------------------------+--------------------------+------------+\n");
    }

    printf("| Total de vinculos: %-57d |\n", arvoreVazia(arvore) ? 0 : contarVinculos(arvore->raiz));
    printf("+------------------------------------------------------------------------------+\n");
}

void liberarArvore(Arvore *arvore)
{
    if (arvore == NULL)
    {
        return;
    }

    liberarNo(arvore->raiz);
    free(arvore);
}