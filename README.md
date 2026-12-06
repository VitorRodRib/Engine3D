🌎 **Read this in [English](README.en.md)**

# Engine 3D

Uma engine 3D em desenvolvimento, implementada em C++17 com SDL2, que já
consegue carregar e exibir modelos tridimensionais no formato OBJ.

## Sobre o projeto

O projeto tem como objetivo desenvolver uma engine 3D própria, desde os
fundamentos matemáticos e gráficos até os sistemas necessários para
executar jogos.

Atualmente, o foco está na construção da estrutura básica da engine e na
implementação de um pipeline de renderização 3D.

## Tecnologias

- **C++17** — linguagem de programação.
- **SDL2** — criação da janela, gerenciamento de eventos e suporte à aplicação.
- **CMake** — configuração e gerenciamento da compilação.
- **OBJ** — formato utilizado para carregar modelos 3D.

## Carregamento de modelos OBJ

O carregador atual interpreta as posições dos vértices e as faces do
arquivo OBJ. As faces são convertidas em triângulos, permitindo que
modelos com faces triangulares ou polígonos com mais de três vértices
sejam representados pela estrutura de malha da engine.

Os índices de coordenadas de textura (`vt`) e de normais (`vn`) ainda
não são armazenados. Embora o parser consiga encontrar os índices de
posição em referências como `v`, `v/vt`, `v//vn` e `v/vt/vn`, somente os
índices de posição são utilizados.

Consequentemente, o carregador ainda não preserva informações de
textura, normais ou materiais do arquivo OBJ. A triangulação em leque
também é uma abordagem simplificada, mais adequada a polígonos convexos.

## Como executar

### Pré-requisitos

- Compilador C++ com suporte a C++17;
- CMake 3.28 ou superior;
- SDL2 instalada e configurada para ser encontrada pelo CMake.

### Compilação

Na raiz do projeto, execute:

```bash
cmake -S . -B build
cmake --build build
```

### Execução

O executável recebe o caminho de um modelo OBJ como argumento. Por exemplo, no Linux:

```bash
./build/Engine3D 3Dmodel.obj
```

No Windows, o caminho do executável depende do gerador utilizado pelo CMake. Com o Visual Studio, por exemplo:

```powershell
.\build\Debug\Engine3D.exe 3Dmodel.obj
```

Os caminhos relativos dos modelos são interpretados a partir do diretório de trabalho em que o programa é executado. Portanto, execute os comandos a partir da raiz do projeto ou informe um caminho adequado.
