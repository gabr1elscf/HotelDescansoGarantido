# Como reproduzir os testes

Os testes são implementados em C++17 e usam diretórios temporários exclusivos,
removidos ao final. Eles não alteram a pasta `dados` do operador.

## Compilação direta — PowerShell

Execute na raiz, com `g++` no PATH e a pasta `build` existente:

```powershell
$fontes = Get-ChildItem src/*.cpp | Where-Object Name -ne 'main.cpp' | ForEach-Object FullName
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude @fontes tests/testes.cpp -o build/testes.exe
.\build\testes.exe build/resultados.md
```

O último argumento é opcional: define onde gravar o relatório Markdown com
entradas, resultados esperados, resultados obtidos e aprovação por caso.
Código de saída zero significa que todas as verificações passaram.

## Compilação direta — shell POSIX

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude $(find src -name '*.cpp' ! -name main.cpp) tests/testes.cpp -o build/testes
./build/testes build/resultados.md
```

## CMake / CTest

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Cobertura

| Grupo | Casos exercitados |
| --- | --- |
| Entradas | Textos vazios e longos, inteiros, valores negativos, casas decimais, datas inexistentes e anos bissextos |
| Cadastros | Códigos distintos, duplicidades de identidade e código, quartos repetidos, campos obrigatórios e pesquisas |
| Estadias | Referências inexistentes, hóspedes inválidos, capacidade, ocupação, cinco formas de conflito histórico e períodos adjacentes |
| Baixa e fidelidade | Total em centavos, baixa repetida, desocupação e soma de pontos de múltiplas estadias |
| Persistência | UTF-8, códigos após reabertura, baixa persistida, temporário incompleto, arquivos ausentes/vazios/truncados e falha de escrita |
| Terminal | Todas as opções do menu, entradas inválidas, comprovante de cobrança e EOF durante cadastro |

As verificações do terminal injetam os fluxos de entrada e saída na mesma
classe usada pelo executável. A execução do binário em processos separados
é registrada no relatório de entrega.

Veja os resultados efetivamente obtidos em [RESULTADOS_TESTES.md](RESULTADOS_TESTES.md).
