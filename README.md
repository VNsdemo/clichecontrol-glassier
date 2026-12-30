# Clichê Control

Aplicativo desktop nativo da PP Print para gestão, localização e rastreabilidade de clichês.

## Fundação

O projeto é desenvolvido em C++ sobre o framework [Glassier](https://github.com/JeanxPereira/Glassier), incluído como submódulo Git em `external/Glassier`.

O submódulo fixa uma revisão específica do Glassier. Para inicializar ou atualizar a cópia local:

```powershell
git clone --recurse-submodules https://github.com/VNsdemo/clichecontrol-glassier.git
cd clichecontrol-glassier
git submodule update --init --recursive
```

## Requisitos de build (Windows)

- Clang 19+ com suporte a C++26
- CMake 3.28+
- Ninja Multi-Config
- Vulkan SDK
- Windows 10 SDK

Instale as dependências do Glassier conforme `external/Glassier/Dist/Windows/Dependencies.txt`.

## Compilar

```powershell
cmake --preset windows
cmake --build --preset windows-release
```

Os executáveis Release são configurados para `%LOCALAPPDATA%\\ClicheControl\\Apps`.

## Organização

- `external/Glassier`: framework gráfico upstream, sem alterações locais.
- `Apps/ClicheControl`: aplicação PP Print construída sobre Glassier.
- `Docs`: decisões de produto, processos e especificações funcionais do Clichê Control.

## Princípio de reconstrução

Da implementação antiga serão reaproveitados somente os processos operacionais, regras de negócio, requisitos e conhecimento do trabalho da PP Print. Nenhum código anterior será incorporado.

O Glassier permanece como submódulo apontando para o repositório original. Antes de redistribuir binários ou publicar uma cópia do código do framework, confirme os termos de uso com seu autor.
