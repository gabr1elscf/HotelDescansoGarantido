# Relatório de entrega

Verificação realizada em **15/12/2026**, no Windows, com **GCC 16.2.0**
(distribuição portátil w64devkit). As datas dos commits são as datas históricas
de referência solicitadas, de 08 a 10/12/2025, e não a data real da execução.

## Sistema entregue

Implementação exclusivamente em C++17, com menu de 14 opções: cadastro de
clientes, funcionários, quartos e estadias; baixa; pesquisas por código ou
nome; histórico por cliente; fidelidade e listagens dos quatro cadastros.

Os módulos estão divididos entre `include/` e `src/`, conforme a árvore do
README. `tests/` contém a suíte C++; `docs/` reúne planejamento, reprodução
dos testes, resultados e histórico. `build/hotel.exe` e `build/testes.exe`
são artefatos locais ignorados pelo Git.

As regras verificam identidade duplicada, códigos únicos, referências,
capacidade, datas, ocupação e histórico de períodos. A baixa calcula em
centavos, libera o quarto e não pode ser repetida. A fidelidade acumula
10 pontos por diária de todas as estadias, ativas e finalizadas.

## Compilação e execução

Comando da compilação direta, usando o caminho completo do g++ portátil
na máquina de verificação:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o build/hotel.exe
```

Resultado: compilação concluída, sem erros e sem avisos relevantes.

Também foi configurada e compilada a alternativa CMake com o gerador
`MinGW Makefiles`, utilizando `make.exe` da mesma distribuição.
O CTest aprovou `regras_e_persistencia`: 1 suíte executada, zero falhas.

## Resultados dos testes

**133 verificações aprovadas; zero falhas.** O relatório
[RESULTADOS_TESTES.md](RESULTADOS_TESTES.md) apresenta cada entrada, saída
esperada, saída obtida e resultado. As instruções de reprodução estão em
[TESTES.md](TESTES.md).

Além dos testes de fluxo com entrada e saída injetadas, o executável foi
verificado em três processos independentes:

| Execução | Entrada resumida | Esperado | Obtido |
| --- | --- | --- | --- |
| 1 | Ana; funcionário Joao; quarto 101, capacidade 2, diária R$ 150,25; estadia 01/12/2025 a 04/12/2025; sair | Registros salvos e estadia de 3 diárias | Aprovado |
| 2 | Reabrir mesma pasta; listar registros; consultar pontos; baixar estadia 1 | Cadastros recuperados, 30 pontos e total R$ 450,75 | Aprovado |
| 3 | Reabrir novamente; listar quartos e estadias | Quarto desocupado e estadia finalizada | Aprovado |

Os registros binários são publicados em conjuntos de quatro arquivos por
versão. A suíte verificou reabertura, nomes UTF-8, códigos persistentes,
baixa persistida, temporário incompleto, corrupção e falha de escrita.

## Histórico e GitHub

- Branch principal: `main`.
- Repositório: <https://github.com/gabr1elscf/HotelDescansoGarantido>.
- Total final: **28 commits**, sem commit extra para a remoção do original.
- Datas de autoria e registro: **08/12/2025 a 10/12/2025**, com fuso `-03:00`.
- As mensagens e datas de cada etapa estão em [HISTORICO.md](HISTORICO.md).
- O commit original `19b41648e881572223600e421c1ba0227de20b51`, cuja mensagem
  efetiva era `Initial commit`, foi removido da ancestralidade da `main`.
- O README antigo não integra as árvores do novo histórico. A nova apresentação
  está presente no projeto e na branch principal do GitHub.

A conferência final compara o identificador local com `git ls-remote`, faz
`git fetch`, conta os commits de `origin/main` e verifica a ausência do hash
original na sua ancestralidade. Cópias de segurança do histórico anterior
foram preservadas em arquivos `.bundle` fora da pasta do projeto.

## Limites documentados

Uso por uma instância por diretório de dados. As versões anteriores permanecem
no disco e não há compactação automática. As buscas ignoram maiúsculas ASCII,
mas não oferecem normalização Unicode completa. A publicação por renomeação
evita versões parcialmente publicadas em falhas comuns de escrita; não oferece
garantia contra perda de energia ou falha física do dispositivo.

O quarto continua ocupado até a baixa, mesmo para datas futuras. Essa decisão
segue a exigência de aceitar novas estadias somente em quartos desocupados.
