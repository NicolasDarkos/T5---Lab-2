#include <stdio.h>

#include "arvore.h"
#include "menu.h"

int main(void)
{
    Arvore *arvore = criarArvore();
    int opcao;

    if (arvore == NULL)
    {
        return 1;
    }

    do
    {
        exibirMenu();
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
            case 1:
                cadastrarCurso(arvore);
                break;

            case 2:
                excluirCurso(arvore);
                break;

            case 3:
                imprimirCursos(arvore);
                break;

            case 4:
                matricularAluno(arvore);
                break;

            case 5:
                desmatricularAluno(arvore);
                break;

            case 6:
                imprimirAlunosDoCurso(arvore);
                break;

            case 7:
                imprimirVinculos(arvore);
                break;

            case 0:
                printf("\nEncerrando...\n");
                break;

            default:
                printf("\n[ERRO] Opcao invalida.\n");
                break;
        }
    } while (opcao != 0);

    liberarArvore(arvore);

    return 0;
}