# Informações sobre o desenvolvimento do projeto

## Identificação Pessoal

_Preencha os dados abaixo para identificar a autoria do trabalho._

- Nome: Gabriel Henrique Rocha de Carvalho / Loren ... (Ambos trocaram de dupla)
- Email: gabrielhenriquerc11@gmail.com /
- Turma: T01

## Introdução

O projeto consiste em um leitor de arquivos e diretorios que devolve estátisticas como: Linguagem, Numero de linhas de comentarios, código...

## Dificuldades encontradas

_Descreva aqui eventuais dificuldades que você enfrentou ao desenolver o projeto._

Aqui alguns exemplos (não exaustivos) de possíveis dificuldades:

- Sintaxe do C++ da linguagem,
- Ferramentas utilizadas,
- Mecanismos de submissão,
- Dificuldade com os algoritmos,
- Problemas pessoais,
- Dificuldade em entender o problema,
- Dificuldade em saber como começar o projeto,
- Outra forma não citada acima.

## Pontuação do projeto

_Preencha os itens que você implementou, indicando qual a nota esperada para cada item._

| Item                                                | Valor máximo | Valor esperado |
| --------------------------------------------------- | :----------: | :------------: |
| Read one or multiple source file                    |      10      |        10      |
| Read a list of files from a directory               |      10      |        10      |
| Read a list of files recursively from a directory   |      8       |        8       |
| Show help as requested `-h`                         |      4       |        4       |
| Treat error situations                              |      10      |        10      |
| Show correct number of blank lines                  |      5       |                |
| Show correct number of comment lines                |      10      |                |
| Show correct number of doc comment lines            |      10      |                |
| Show correct number of code lines                   |      10      |                |
| Show correct number of total lines                  |      5       |                |
| Show the type of source file                        |      5       |        5       |
| Show percentages as requested                       |      10      |                |
| Show consolidation at the bottom of a table         |      5       |        5       |
| Table is formatted as requested                     |      8       |        8       |
| The project contains at least one struct or classes |      5       |                |
| Overall evaluation of the program                   |      5       |        5       |

## Compiling and Runnig

- Rode na raiz do projeto:
```bash
cmake -S . -B build
```

- Compile o executável `sloc`:

```bash
cmake --build build
```

Execute o programa a partir da raiz do projeto:

```bash
./build/sloc
```

## Utilização de Inteligência Artificial

_Indique aqui se você usou algum tipo de IA, modelo usado e finalidade._

Exemplos de finalidades:

- Tutoria, explicando conceitos,
- Gerar documentação para o código no formato doxygen,
- Sugestões de estratégias,
- Explicação do enunciado do projeto,
- Explicação sobre erros de compilação,
- _Fazer o projeto por você_ (😱),
- Explicações sobre o conteúdo do projeto,
- Outra forma não citada acima.
