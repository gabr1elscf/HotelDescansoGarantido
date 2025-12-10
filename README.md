# Hotel Descanso Garantido

### Gestão organizada. Hospedagens sem conflitos.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Terminal](https://img.shields.io/badge/interface-terminal-283593)
![Binário](https://img.shields.io/badge/persist%C3%AAncia-bin%C3%A1ria-00796B)
![Acadêmico](https://img.shields.io/badge/projeto-acad%C3%AAmico-6A1B9A)

Sistema de gerenciamento hoteleiro desenvolvido em **C++**, pensado para as
operações do Hotel Descanso Garantido, no centro de **Itacaré, Bahia**.
Clientes, equipe, quartos e estadias reunidos em uma interface de terminal,
com validações e armazenamento permanente em arquivos binários.

> **A proposta:** substituir planilhas e cadernos por registros consistentes,
> com atenção especial à prevenção de hospedagens conflitantes no mesmo quarto.

---

## Funcionalidades

| Área | O que você pode fazer |
| :--- | :--- |
| **Clientes** | Cadastrar com código automático, impedir duplicidades, pesquisar por nome ou código e listar. |
| **Equipe** | Registrar funcionários com cargo e salário; pesquisar e listar os dados. |
| **Quartos** | Definir número único, capacidade e diária; acompanhar a ocupação. |
| **Estadias** | Validar datas, calcular diárias e selecionar automaticamente um quarto adequado. |
| **Disponibilidade** | Verificar ocupação, capacidade e sobreposições no histórico. |
| **Baixa** | Calcular o total, finalizar a estadia e liberar o quarto, sem permitir baixa repetida. |
| **Fidelidade** | Acumular **10 pontos por diária**, somando todas as estadias do cliente. |
| **Dados** | Gravar os quatro cadastros em arquivos binários e recuperá-los ao reiniciar. |

## Regras da hospedagem

- **Check-in às 14h** e **check-out às 12h**. Entrada em 08/12 e saída em 10/12
  correspondem a duas diárias.
- A saída precisa ser posterior à entrada; datas inexistentes são rejeitadas.
- Um quarto recebe uma estadia somente quando está desocupado, comporta os
  hóspedes e não apresenta sobreposição no histórico.
- A estadia mantém o quarto ocupado até a baixa, inclusive para datas futuras.
  Para registrar outro período nesse quarto, finalize a anterior.
- Períodos adjacentes são permitidos após a baixa: saída em 10/12 às 12h permite
  nova entrada em 10/12 às 14h.
- Estadias finalizadas também participam da análise de conflitos, impedindo
  registros retroativos sobrepostos.
- Valores usam **centavos inteiros**, aceitam zero e rejeitam negativos.
- Clientes e funcionários são duplicados quando têm o mesmo nome e telefone,
  ignorando espaços nas extremidades e maiúsculas ASCII. Homônimos com
  telefones diferentes são permitidos.

## Tecnologias

| Recurso | Aplicação |
| :--- | :--- |
| **C++17** | Implementação do sistema e dos testes. |
| **Biblioteca padrão** | Coleções, strings, fluxos, arquivos e diretórios. |
| **GCC / g++** | Compilação com avisos habilitados. |
| **CMake** — opcional | Compilação e execução dos testes com CTest. |
| **Git** | Registro das etapas de desenvolvimento. |

Não há dependências externas de execução ou banco de dados.

## Compilar e executar

### Requisitos

- Compilador com suporte a **C++17 e `std::filesystem`**; recomenda-se GCC 9+.
- Permissão de escrita no diretório escolhido para os dados.
- CMake 3.16+ apenas para a alternativa com CMake.

### Compilação direta com g++

Na raiz do projeto:

```sh
mkdir build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o build/hotel
```

No Windows, utilize `-o build/hotel.exe`. O compilador deve estar no `PATH` ou
ser chamado pelo caminho completo. Se `build` já existir, pule o `mkdir`.

```sh
# Linux / macOS
./build/hotel

# Windows PowerShell
.\build\hotel.exe
```

Por padrão, os arquivos ficam em `dados`, relativo ao diretório de execução.
Você pode escolher outro local:

```sh
./build/hotel "meus-dados"
```

No PowerShell: `.\build\hotel.exe "meus-dados"`.

### Alternativa com CMake

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Em geradores com múltiplas configurações, acrescente `--config Debug` à
compilação e `-C Debug` ao CTest; o executável ficará em `build/Debug`.

## Um fluxo de utilização

1. Cadastre o cliente e anote o código gerado.
2. Cadastre os quartos com capacidade e diária.
3. Selecione **Cadastrar estadia** e informe cliente, hóspedes, entrada e saída.
4. O sistema escolhe o quarto disponível de menor capacidade suficiente;
   em empate, escolhe o menor número.
5. Consulte as estadias e os pontos pelo nome ou código do cliente.
6. Realize a **baixa** para apresentar o total e liberar o quarto.
7. Encerre pela opção **14**; os dados confirmados permanecem salvos.

Entradas inválidas são informadas no terminal. Interromper a entrada durante
um cadastro não grava um registro parcial.

## Organização dos arquivos

```text
HotelDescansoGarantido/
├── include/                # Modelos e contratos dos módulos
│   ├── modelos.h           # Cliente, funcionário, quarto e estadia
│   ├── hotel.h             # Operações do sistema
│   ├── arquivos.h          # Persistência
│   ├── binario.h           # Leitura/escrita de inteiros e textos
│   ├── serializacao.h      # Formato de cada registro
│   ├── integridade.h       # Consistência entre os registros
│   ├── validacoes.h        # Textos, números, dinheiro e datas
│   └── terminal.h          # Interface interativa
├── src/
│   ├── main.cpp            # Inicialização
│   ├── hotel.cpp           # Confirmação das alterações
│   ├── cliente.cpp         # Cadastro de clientes
│   ├── funcionario.cpp     # Cadastro de funcionários
│   ├── quarto.cpp          # Cadastro de quartos
│   ├── disponibilidade.cpp # Ocupação, capacidade e conflitos
│   ├── estadia.cpp         # Registro e alocação de estadias
│   ├── baixa.cpp           # Encerramento e cobrança
│   ├── consultas.cpp       # Pesquisas e histórico por cliente
│   ├── fidelidade.cpp      # Pontuação acumulada
│   ├── datas.cpp           # Calendário e diárias
│   ├── validacoes.cpp      # Validação das entradas
│   ├── arquivos.cpp        # Versões de arquivos binários
│   ├── serializacao.cpp    # Conversão dos campos
│   ├── entrada.cpp         # Leitura segura do terminal
│   ├── terminal.cpp        # Menu principal
│   └── menu_*.cpp          # Cadastros, hospedagem e consultas
├── tests/                  # Testes automatizados em C++
├── docs/                   # Planejamento e verificação
├── CMakeLists.txt
└── README.md
```

`build/` e `dados/` são gerados durante o uso e não integram o versionamento.

## Persistência em arquivos binários

Cada alteração confirmada grava uma versão completa contendo:

```text
dados/
└── 0000000000000001/
    ├── clientes.dat
    ├── funcionarios.dat
    ├── quartos.dat
    └── estadias.dat
```

Os arquivos identificam formato, tipo e quantidade de registros. Inteiros usam
representação explícita em little-endian; textos são gravados com tamanho e
conteúdo. **Objetos `std::string` nunca são gravados pela imagem de memória
da estrutura.**

A escrita ocorre primeiro em um diretório temporário. Após fechar os quatro
arquivos com sucesso, o diretório é renomeado para publicar a nova versão.
A abertura recupera a versão numérica mais recente e ignora temporários
incompletos. Arquivos inválidos ou truncados geram uma mensagem de erro,
sem substituir silenciosamente os registros por uma base vazia.

As versões anteriores são mantidas. Para backup, copie todo o diretório de
dados com o programa fechado. Utilize **uma instância por diretório de dados**;
não há coordenação para acesso simultâneo por vários processos. A estratégia
não garante recuperação contra falha física do disco ou perda de energia.

## Qualidade e desenvolvimento acadêmico

Interface, regras de negócio e armazenamento têm responsabilidades separadas.
Os testes em C++ cobrem validações, cadastros, conflitos, baixa, fidelidade,
reabertura dos arquivos, corrupção e falhas de escrita.

Consulte o [planejamento do projeto](docs/PLANEJAMENTO.md), as
[instruções para testar](docs/TESTES.md) e os
[resultados obtidos](docs/RESULTADOS_TESTES.md). O
[relatório de entrega](docs/ENTREGA.md) reúne a verificação final e o histórico.
As datas históricas
solicitadas para os commits representam uma organização retrospectiva das
etapas acadêmicas.

---

**Hotel Descanso Garantido · Itacaré — BA**  
Projeto acadêmico de gerenciamento hoteleiro com programação modular em C++.
