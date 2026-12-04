#include "menu.h"

void exibirMenu(void)
{
    printf("\n+--------------------------------------+\n");
    printf("| %-36s |\n", "CURSOS DA UFSM");
    printf("+--------------------------------------+\n");
    printf("| %-36s |\n", "1) Inserir curso");
    printf("| %-36s |\n", "2) Excluir curso");
    printf("| %-36s |\n", "3) Imprimir arvore de cursos");
    printf("| %-36s |\n", "4) Inserir aluno em um curso");
    printf("| %-36s |\n", "5) Excluir aluno de um curso");
    printf("| %-36s |\n", "6) Imprimir alunos de um curso");
    printf("| %-36s |\n", "7) Imprimir vinculos aluno-curso");
    printf("| %-36s |\n", "0) Sair");
    printf("+--------------------------------------+\n");
}

void cadastrarCurso(Arvore *arvore)
{
    int codigo, resultado;
    char nome[TAM_NOME_CURSO];
    char centro[TAM_CENTRO];
    Curso *curso;

    printf("Digite o codigo do curso: ");
    scanf("%d", &codigo);
    
    if (buscarCurso(arvore, codigo) != NULL)
    {
        printf("\n[ERRO] Ja existe um curso com o codigo %d.\n", codigo);
        return;
    }

    printf("Digite o nome do curso: ");
    scanf(" %99[^\n]", nome);

    printf("Digite o centro do curso: ");
    scanf(" %59[^\n]", centro);

    curso = criarCurso(codigo, nome, centro);

    if (curso == NULL)
    {
        printf("\n[ERRO] Nao foi possivel cadastrar o curso.\n");
        return;
    }

    resultado = inserirCurso(arvore, curso);

    if (resultado == 1)
    {
        printf("\n[OK] Curso %d (%s) inserido na arvore.\n", curso->codigo, curso->nome);
    }
    else
    {
        liberarCurso(curso);
        printf("\n[ERRO] Nao foi possivel inserir o curso na arvore.\n");
    }
}

void excluirCurso(Arvore *arvore)
{
    int codigo, alunos;
    Curso *curso;

    printf("Digite o codigo do curso que sera excluido: ");
    scanf("%d", &codigo);

    curso = buscarCurso(arvore, codigo);

    if (curso == NULL)
    {
        printf("\n[ERRO] Curso %d nao encontrado.\n", codigo);
        return;
    }

    alunos = curso->alunos->totalAlunos;

    if (removerCurso(arvore, codigo))
    {
        printf("\n[OK] Curso %d excluido (%d aluno(s) matriculado(s) tambem removido(s)).\n", codigo, alunos);
    }
    else
    {
        printf("\n[ERRO] Nao foi possivel excluir o curso %d.\n", codigo);
    }
}

void matricularAluno(Arvore *arvore)
{
    int codigo, matricula, anoIngresso, resultado;
    char nome[TAM_NOME_ALUNO];
    Curso *curso;

    printf("Digite o codigo do curso: ");
    scanf("%d", &codigo);

    curso = buscarCurso(arvore, codigo);

    if (curso == NULL)
    {
        printf("\n[ERRO] Curso %d nao encontrado.\n", codigo);
        return;
    }

    printf("Digite o numero de matricula: ");
    scanf("%d", &matricula);

    printf("Digite o nome do aluno: ");
    scanf(" %99[^\n]", nome);

    printf("Digite o ano de ingresso: ");
    scanf("%d", &anoIngresso);

    resultado = inserirAluno(curso->alunos, matricula, nome, anoIngresso);

    if (resultado == 1)
    {
        printf("\n[OK] Aluno %d (%s) matriculado no curso %s.\n", matricula, nome, curso->nome);
    }
    else if (resultado == 0)
    {
        printf("\n[ERRO] Ja existe um aluno com a matricula %d no curso %s.\n", matricula, curso->nome);
    }
    else
    {
        printf("\n[ERRO] Nao foi possivel matricular o aluno.\n");
    }
}

void desmatricularAluno(Arvore *arvore)
{
    int codigo, matricula;
    Curso *curso;

    printf("Digite o codigo do curso: ");
    scanf("%d", &codigo);

    curso = buscarCurso(arvore, codigo);

    if (curso == NULL)
    {
        printf("\n[ERRO] Curso %d nao encontrado.\n", codigo);
        return;
    }

    imprimirAlunos(curso->alunos, curso->nome);

    if (listaAlunosVazia(curso->alunos))
    {
        return;
    }

    printf("Digite a matricula do aluno que sera excluido: ");
    scanf("%d", &matricula);

    if (removerAluno(curso->alunos, matricula))
    {
        printf("\n[OK] Aluno %d removido do curso %s.\n", matricula, curso->nome);
    }
    else
    {
        printf("\n[ERRO] Matricula %d nao encontrada no curso %s.\n", matricula, curso->nome);
    }
}

void imprimirAlunosDoCurso(Arvore *arvore)
{
    int codigo;
    Curso *curso;

    printf("Digite o codigo do curso: ");
    scanf("%d", &codigo);

    curso = buscarCurso(arvore, codigo);

    if (curso == NULL)
    {
        printf("\n[ERRO] Curso %d nao encontrado.\n", codigo);
        return;
    }

    imprimirAlunos(curso->alunos, curso->nome);
}