#ifndef MENU_H
#define MENU_H

#include "arvore.h"

void exibirMenu(void);

void cadastrarCurso(Arvore *arvore);

void excluirCurso(Arvore *arvore);

void matricularAluno(Arvore *arvore);

void desmatricularAluno(Arvore *arvore);

void imprimirAlunosDoCurso(Arvore *arvore);

#endif