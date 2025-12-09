# Relatório de entrega

Verificação realizada no Windows, com **GCC 16.2.0**
(distribuição portátil w64devkit).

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

## Repositório

- Branch principal: `main`.
- Repositório: <https://github.com/gabr1elscf/HotelDescansoGarantido>.

## Limites documentados

Uso por uma instância por diretório de dados. As versões anteriores permanecem
no disco e não há compactação automática. As buscas ignoram maiúsculas ASCII,
mas não oferecem normalização Unicode completa. A publicação por renomeação
evita versões parcialmente publicadas em falhas comuns de escrita; não oferece
garantia contra perda de energia ou falha física do dispositivo.

O quarto continua ocupado até a baixa, mesmo para datas futuras. Essa decisão
segue a exigência de aceitar novas estadias somente em quartos desocupados.
