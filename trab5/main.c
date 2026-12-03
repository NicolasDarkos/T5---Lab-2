#include <stdio.h>
#include "arvore.h"
#include "menu.h"

int main(void)
{
    Arvore* cursos = arv_cria();
    if (cursos == NULL) {
        printf("Erro: memoria insuficiente.\n");
        return 1;
    }

    menu_executa(cursos);

    arv_libera(cursos);
    return 0;
}