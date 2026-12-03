#include <stdio.h>
#include "menu.h"

enum {
    OP_SAIR = 0,
    OP_INSERE_CURSO,
    OP_REMOVE_CURSO,
    OP_IMPRIME_CURSOS,
    OP_INSERE_ALUNO,
    OP_REMOVE_ALUNO,
    OP_IMPRIME_ALUNOS,
    OP_IMPRIME_VINCULOS
};

static void exibe_menu(void)
{
    printf("\n========== CURSOS DA UFSM ==========\n");
    printf("1 - Inserir curso\n");
    printf("2 - Excluir curso\n");
    printf("3 - Imprimir arvore de cursos (ordenada por codigo)\n");
    printf("4 - Inserir aluno em um curso\n");
    printf("5 - Excluir aluno de um curso\n");
    printf("6 - Imprimir alunos de um curso\n");
    printf("7 - Imprimir vinculos aluno-curso\n");
    printf("0 - Sair\n");
    printf("====================================\n");
    printf("Opcao: ");
}

static void insere_curso(Arvore* arv)
{
    int codigo, r;
    char nome[TAM_NOME_CURSO], centro[TAM_CENTRO];
    Curso* curso;

    printf("Codigo do curso: ");
    scanf("%d", &codigo);
    if (arv_busca(arv, codigo) != NULL) {
        printf("Ja existe um curso com o codigo %d.\n", codigo);
        return;
    }
    printf("Nome do curso: ");
    scanf(" %99[^\n]", nome);
    printf("Centro: ");
    scanf(" %59[^\n]", centro);

    curso = curso_cria(codigo, nome, centro);
    if (curso == NULL) {
        printf("Erro: memoria insuficiente.\n");
        return;
    }
    r = arv_insere(arv, curso);
    if (r == 1) {
        printf("Curso inserido com sucesso.\n");
    } else {
        curso_libera(curso);
        printf("Nao foi possivel inserir o curso.\n");
    }
}

static void remove_curso(Arvore* arv)
{
    int codigo;

    printf("Codigo do curso a excluir: ");
    scanf("%d", &codigo);
    if (arv_remove(arv, codigo))
        printf("Curso %d excluido (junto com seus alunos matriculados).\n", codigo);
    else
        printf("Curso %d nao encontrado.\n", codigo);
}

static void imprime_cursos(const Arvore* arv)
{
    if (arv_vazia(arv)) {
        printf("Nenhum curso cadastrado.\n");
        return;
    }
    printf("\n--- Cursos (ordem crescente de codigo) ---\n");
    arv_imprime(arv);
}

static void insere_aluno(Arvore* arv)
{
    int codigo, matricula, ano, r;
    char nome[TAM_NOME_ALUNO];
    Curso* curso;

    printf("Codigo do curso: ");
    scanf("%d", &codigo);
    curso = arv_busca(arv, codigo);
    if (curso == NULL) {
        printf("Curso %d nao encontrado.\n", codigo);
        return;
    }
    printf("Numero de matricula: ");
    scanf("%d", &matricula);
    printf("Nome do aluno: ");
    scanf(" %99[^\n]", nome);
    printf("Ano de ingresso: ");
    scanf("%d", &ano);

    r = lista_insere(curso->alunos, matricula, nome, ano);
    if (r == 1)
        printf("Aluno inserido no curso %s.\n", curso->nome);
    else if (r == 0)
        printf("Ja existe aluno com a matricula %d neste curso.\n", matricula);
    else
        printf("Erro: memoria insuficiente.\n");
}

static void remove_aluno(Arvore* arv)
{
    int codigo, matricula;
    Curso* curso;

    printf("Codigo do curso: ");
    scanf("%d", &codigo);
    curso = arv_busca(arv, codigo);
    if (curso == NULL) {
        printf("Curso %d nao encontrado.\n", codigo);
        return;
    }
    printf("Matricula do aluno a excluir: ");
    scanf("%d", &matricula);
    if (lista_remove(curso->alunos, matricula))
        printf("Aluno %d removido do curso %s.\n", matricula, curso->nome);
    else
        printf("Aluno %d nao encontrado neste curso.\n", matricula);
}

static void imprime_alunos(const Arvore* arv)
{
    int codigo;
    Curso* curso;

    printf("Codigo do curso: ");
    scanf("%d", &codigo);
    curso = arv_busca(arv, codigo);
    if (curso == NULL) {
        printf("Curso %d nao encontrado.\n", codigo);
        return;
    }
    printf("\n--- Alunos do curso %s ---\n", curso->nome);
    if (lista_vazia(curso->alunos))
        printf("Nenhum aluno matriculado.\n");
    else
        lista_imprime(curso->alunos);
}

static void imprime_vinculos(const Arvore* arv)
{
    if (arv_vazia(arv)) {
        printf("Nenhum curso cadastrado.\n");
        return;
    }
    printf("\n--- Vinculos aluno-curso ---\n");
    arv_imprime_vinculos(arv);
}

void menu_executa(Arvore* arv)
{
    int op;

    do {
        exibe_menu();
        scanf("%d", &op);

        switch (op) {
            case OP_INSERE_CURSO:     insere_curso(arv);     break;
            case OP_REMOVE_CURSO:     remove_curso(arv);     break;
            case OP_IMPRIME_CURSOS:   imprime_cursos(arv);   break;
            case OP_INSERE_ALUNO:     insere_aluno(arv);     break;
            case OP_REMOVE_ALUNO:     remove_aluno(arv);     break;
            case OP_IMPRIME_ALUNOS:   imprime_alunos(arv);   break;
            case OP_IMPRIME_VINCULOS: imprime_vinculos(arv); break;
            case OP_SAIR:             printf("Encerrando...\n"); break;
            default:                  printf("Opcao invalida.\n");
        }
    } while (op != OP_SAIR);
}