TRABALHO 5 - ARVORES BINARIAS DE BUSCA

Alunos: Bruno Belinasso Brasil, Nícolas Focking da Rosa, Vinicius Morais Vilar

ARQUIVOS
- main.c / menu.c / menu.h : menu principal e funcoes de interface (opcoes 1 a 7)
- arvore.c / .h            : ABB de cursos (chave = codigo do curso), insercao, busca, remocao,
                             impressao em-ordem, impressao dos vinculos e liberacao
- curso.c / curso.h        : struct Curso (codigo, nome, centro e lista de alunos), criacao,
                             liberacao e impressao
- aluno.c / aluno.h        : lista encadeada de alunos matriculados, mantida ordenada pelo
                             numero de matricula

O QUE FOI FEITO
1) Inserir curso: o usuario informa codigo, nome e centro. O no e inserido na ABB de acordo
   com o codigo. Nao e permitido codigo repetido. Todo curso nasce com a lista de alunos vazia.
2) Excluir curso: o usuario informa o codigo. Sao tratados os casos de no sem filhos, com um
   filho, com dois filhos (o no e substituido pelo predecessor, o maior da subarvore esquerda,
   ou pelo sucessor quando nao ha subarvore esquerda) e a remocao da raiz (o ponteiro da raiz
   e atualizado). Ao excluir um curso, todos os alunos matriculados nele tambem sao liberados da
   memoria.
3) Imprimir arvore de cursos: caminhamento em-ordem, mostrando codigo, nome e centro dos
   cursos em ordem crescente de codigo.
4) Inserir aluno em um curso: o usuario informa o codigo do curso, a matricula, o nome e o ano
   de ingresso. O aluno e inserido na posicao correta para manter a lista ordenada pela
   matricula. Nao e permitida matricula repetida dentro do mesmo curso.
5) Excluir aluno de um curso: o usuario informa o codigo do curso e a matricula do aluno.
6) Imprimir alunos de um curso: o usuario informa o codigo do curso e e exibida a lista de
   alunos (matricula, nome e ano de ingresso) em ordem crescente de matricula.
7) Imprimir vinculos: percorre a arvore em-ordem e, para cada curso, imprime cada aluno com
   numero de matricula, nome do aluno, nome do curso e centro do curso.
- Menu em repeticao: qualquer opcao pode ser escolhida varias vezes, ate o usuario digitar 0.
- Structs alocadas dinamicamente, sem variaveis globais, codigo dividido em arquivos e
  funcoes, e liberacao de toda a memoria (arvore, cursos e alunos) ao sair.

DECISOES DE PROJETO
- A lista de alunos e inserida de forma ordenada (nao e ordenada depois), conforme pedido.
- O mesmo aluno pode aparecer em cursos diferentes; a matricula so precisa ser unica dentro
  de cada curso.
- Na remocao de um curso com dois filhos, os ponteiros dos dados (Curso) sao trocados com o
  substituto, evitando copiar a lista de alunos.
- As structs Aluno, ListaAlunos, Curso, No e Arvore sao definidas nos arquivos .h, com
  funcoes especificas para manipulacao e liberacao de memoria em cada modulo.
- Nao ha validacao da entrada do usuario (o programa assume que os dados sao digitados
  corretamente). Nomes com espacos sao aceitos.