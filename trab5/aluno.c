#include "aluno.h"

ListaAlunos *criarListaAlunos(void)
{
    ListaAlunos *lista = (ListaAlunos *)malloc(sizeof(ListaAlunos));

    if (lista == NULL)
    {
        printf("[ERRO] Falha na alocacao de memoria para a lista de alunos.\n");
        return NULL;
    }

    lista->inicio = NULL;
    lista->totalAlunos = 0;

    return lista;
}

int listaAlunosVazia(ListaAlunos *lista)
{
    if (lista == NULL || lista->inicio == NULL)
    {
        return 1;
    }

    return 0;
}

int inserirAluno(ListaAlunos *lista, int matricula, const char *nome, int anoIngresso)
{
    Aluno *novo;
    Aluno *atual;
    Aluno *anterior = NULL;

    if (lista == NULL)
    {
        return -1;
    }

    atual = lista->inicio;

    while (atual != NULL && atual->matricula < matricula)
    {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual != NULL && atual->matricula == matricula)
    {
        return 0;
    }

    novo = (Aluno *)malloc(sizeof(Aluno));

    if (novo == NULL)
    {
        printf("[ERRO] Falha na alocacao de memoria para o aluno.\n");
        return -1;
    }

    novo->matricula = matricula;
    strncpy(novo->nome, nome, TAM_NOME_ALUNO - 1);
    novo->nome[TAM_NOME_ALUNO - 1] = '\0';
    novo->anoIngresso = anoIngresso;
    novo->prox = atual;

    if (anterior == NULL)
    {
        lista->inicio = novo;
    }
    else
    {
        anterior->prox = novo;
    }

    lista->totalAlunos++;

    return 1;
}

int removerAluno(ListaAlunos *lista, int matricula)
{
    Aluno *atual;
    Aluno *anterior = NULL;

    if (listaAlunosVazia(lista))
    {
        return 0;
    }

    atual = lista->inicio;

    while (atual != NULL && atual->matricula < matricula)
    {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual == NULL || atual->matricula != matricula)
    {
        return 0;
    }

    if (anterior == NULL)
    {
        lista->inicio = atual->prox;
    }
    else
    {
        anterior->prox = atual->prox;
    }

    lista->totalAlunos--;

    free(atual);

    return 1;
}

void imprimirAlunos(ListaAlunos *lista, const char *nomeCurso)
{
    Aluno *atual;

    printf("\n+-------------------------------------------------------+\n");
    printf("| ALUNOS DO CURSO: %-36.36s |\n", nomeCurso);

    if (listaAlunosVazia(lista))
    {
        printf("+-------------------------------------------------------+\n");
        printf("| %-53s |\n", "Nenhum aluno matriculado.");
        printf("+-------------------------------------------------------+\n");
    }
    else
    {
        printf("+-----------+--------------------------------+----------+\n");
        printf("| MATRICULA | NOME                           | INGRESSO |\n");
        printf("+-----------+--------------------------------+----------+\n");

        atual = lista->inicio;

        while (atual != NULL)
        {
            printf("| %-9d | %-30.30s | %-8d |\n", atual->matricula, atual->nome, atual->anoIngresso);
            atual = atual->prox;
        }

        printf("+-----------+--------------------------------+----------+\n");
    }

    printf("| Total de alunos: %-36d |\n", (lista == NULL) ? 0 : lista->totalAlunos);
    printf("+-------------------------------------------------------+\n");
}

void imprimirVinculosAlunos(ListaAlunos *lista, const char *nomeCurso, const char *centro)
{
    Aluno *atual;

    if (lista == NULL)
    {
        return;
    }

    atual = lista->inicio;

    while (atual != NULL)
    {
        printf("| %-9d | %-24.24s | %-24.24s | %-10.10s |\n",
               atual->matricula, atual->nome, nomeCurso, centro);
        atual = atual->prox;
    }
}

void liberarListaAlunos(ListaAlunos *lista)
{
    Aluno *atual;
    Aluno *proximo;

    if (lista == NULL)
    {
        return;
    }

    atual = lista->inicio;

    while (atual != NULL)
    {
        proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    free(lista);
}