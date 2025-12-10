# Resultados dos testes automatizados

| Caso | Entrada / cenario | Saida esperada | Saida obtida | Resultado |
| --- | --- | --- | --- | --- |
| 1 | Diarias 28/02/2024 a 01/03/2024 (bissexto) | 2 | 2 | Aprovado |
| 2 | Diarias 28/02/2025 a 01/03/2025 | 1 | 1 | Aprovado |
| 3 | Virada do ano 31/12/2025 a 02/01/2026 | 2 | 2 | Aprovado |
| 4 | Seculo bissexto 28/02/2000 a 01/03/2000 | 2 | 2 | Aprovado |
| 5 | Data 29/02/2025 | Rejeitar  | Dia inexistente no calendario. | Aprovado |
| 6 | Data 29/02/1900 | Rejeitar  | Dia inexistente no calendario. | Aprovado |
| 7 | Data 31/04/2025 | Rejeitar  | Dia inexistente no calendario. | Aprovado |
| 8 | Data 00/01/2025 | Rejeitar  | Dia inexistente no calendario. | Aprovado |
| 9 | Data 01/13/2025 | Rejeitar  | Data fora do intervalo 1900 a 9999. | Aprovado |
| 10 | Data 1/01/2025 | Rejeitar  | Data invalida: use DD/MM/AAAA. | Aprovado |
| 11 | Data 01-01-2025 | Rejeitar  | Data invalida: use DD/MM/AAAA. | Aprovado |
| 12 | Data ab/cd/efgh | Rejeitar  | Data invalida. | Aprovado |
| 13 | Data 01/01/1899 | Rejeitar  | Data fora do intervalo 1900 a 9999. | Aprovado |
| 14 | Entrada igual a saida 01/01/2025 | Rejeitar posterior | Saida deve ser posterior a entrada. | Aprovado |
| 15 | Saida anterior 01/01/2025 a 31/12/2024 | Rejeitar posterior | Saida deve ser posterior a entrada. | Aprovado |
| 16 | Periodos adjacentes [01,03) e [03,05) | 0 | 0 | Aprovado |
| 17 | Contencao [01,10) e [03,05) | 1 | 1 | Aprovado |
| 18 | Valor 123,45 em centavos | 12345 | 12345 | Aprovado |
| 19 | Valor 0 | 0 | 0 | Aprovado |
| 20 | Valor 2.5 | 250 | 250 | Aprovado |
| 21 | Formatar 250 centavos | R$ 2,50 | R$ 2,50 | Aprovado |
| 22 | Valor invalido '-1' | Rejeitar  | Valor invalido: use 123,45, sem sinal ou separador de milhar. | Aprovado |
| 23 | Valor invalido 'nan' | Rejeitar  | Valor invalido: use 123,45, sem sinal ou separador de milhar. | Aprovado |
| 24 | Valor invalido '1,234' | Rejeitar  | Valor invalido: use 123,45, sem sinal ou separador de milhar. | Aprovado |
| 25 | Valor invalido '1.000,00' | Rejeitar  | Valor invalido: use 123,45, sem sinal ou separador de milhar. | Aprovado |
| 26 | Valor invalido '12x' | Rejeitar  | Valor invalido: use 123,45, sem sinal ou separador de milhar. | Aprovado |
| 27 | Valor invalido '' | Rejeitar  | Valor invalido: use 123,45, sem sinal ou separador de milhar. | Aprovado |
| 28 | Valor invalido '9999999999' | Rejeitar  | Valor invalido: use 123,45, sem sinal ou separador de milhar. | Aprovado |
| 29 | Valor invalido '1.' | Rejeitar  | Valor invalido: use 123,45, sem sinal ou separador de milhar. | Aprovado |
| 30 | Inteiro com espacos | 42 | 42 | Aprovado |
| 31 | Inteiro invalido '1x' | Rejeitar  | Numero inteiro invalido. | Aprovado |
| 32 | Inteiro invalido '2147483648' | Rejeitar  | Numero inteiro invalido. | Aprovado |
| 33 | Inteiro invalido '' | Rejeitar  | Informe um numero inteiro. | Aprovado |
| 34 | Inteiro invalido '1.5' | Rejeitar  | Numero inteiro invalido. | Aprovado |
| 35 | Campo obrigatorio com espacos | Rejeitar obrigatorio | Nome obrigatorio. | Aprovado |
| 36 | Campo com 4097 bytes | Rejeitar 4096 | Nome excede 4096 bytes. | Aprovado |
| 37 | Base nova: clientes | 0 | 0 | Aprovado |
| 38 | Primeiro cliente Ana | 1 | 1 | Aprovado |
| 39 | Segundo cliente Bruno | 2 | 2 | Aprovado |
| 40 | Cliente duplicado ANA SILVA e mesmo telefone | Rejeitar ja cadastrado | Cliente ja cadastrado com esse nome e telefone. | Aprovado |
| 41 | Cliente com nome vazio | Rejeitar obrigatorio | Nome obrigatorio. | Aprovado |
| 42 | Cliente com endereco vazio | Rejeitar obrigatorio | Endereco obrigatorio. | Aprovado |
| 43 | Cliente com telefone vazio | Rejeitar obrigatorio | Telefone obrigatorio. | Aprovado |
| 44 | Pesquisa cliente por codigo 1 | Ana Silva | Ana Silva | Aprovado |
| 45 | Pesquisa cliente parcial sILvA | 1 | 1 | Aprovado |
| 46 | Pesquisa cliente inexistente | 0 | 0 | Aprovado |
| 47 | Endereco preservado | Rua A, 10 | Rua A, 10 | Aprovado |
| 48 | Telefone preservado | 73999990000 | 73999990000 | Aprovado |
| 49 | Funcionario Joao salario 200000 centavos | 1 | 1 | Aprovado |
| 50 | Funcionario Maria codigo seguinte | 2 | 2 | Aprovado |
| 51 | Funcionario duplicado JOAO e telefone 73 | Rejeitar ja cadastrado | Funcionario ja cadastrado com esse nome e telefone. | Aprovado |
| 52 | Funcionario salario -1 | Rejeitar Salario | Salario fora do intervalo permitido. | Aprovado |
| 53 | Funcionario cargo vazio | Rejeitar obrigatorio | Cargo obrigatorio. | Aprovado |
| 54 | Pesquisa funcionario por codigo | 200000 | 200000 | Aprovado |
| 55 | Pesquisa funcionario por nome parcial | Recepcionista | Recepcionista | Aprovado |
| 56 | Pesquisa funcionario inexistente | 0 | 0 | Aprovado |
| 57 | Quarto 101 inicialmente desocupado | 0 | 0 | Aprovado |
| 58 | Quarto 101 duplicado | Rejeitar ja cadastrado | Numero de quarto ja cadastrado. | Aprovado |
| 59 | Quarto numero zero | Rejeitar positivo | Numero do quarto deve ser positivo. | Aprovado |
| 60 | Quarto capacidade zero | Rejeitar positiva | Capacidade deve ser positiva. | Aprovado |
| 61 | Quarto diaria negativa | Rejeitar Diaria | Diaria fora do intervalo permitido. | Aprovado |
| 62 | Integridade: codigo de cliente duplicado | Rejeitar duplicado | Codigo de cliente duplicado. | Aprovado |
| 63 | Integridade: codigo de funcionario duplicado | Rejeitar duplicado | Codigo de funcionario duplicado. | Aprovado |
| 64 | Falhas nao criam clientes extras | 2 | 2 | Aprovado |
| 65 | Falhas nao criam funcionarios extras | 2 | 2 | Aprovado |
| 66 | Estadia cliente 999 inexistente | Rejeitar Cliente inexistente | Cliente inexistente. | Aprovado |
| 67 | Estadia quarto 999 inexistente | Rejeitar Quarto inexistente | Quarto inexistente. | Aprovado |
| 68 | Estadia zero hospedes | Rejeitar positiva | Quantidade de hospedes deve ser positiva. | Aprovado |
| 69 | Estadia hospedes negativos | Rejeitar positiva | Quantidade de hospedes deve ser positiva. | Aprovado |
| 70 | Estadia 3 hospedes em quarto capacidade 2 | Rejeitar Nenhum quarto | Nenhum quarto disponivel com capacidade suficiente no periodo. | Aprovado |
| 71 | Estadia com saida igual | Rejeitar posterior | Saida deve ser posterior a entrada. | Aprovado |
| 72 | Estadia com data inexistente | Rejeitar inexistente | Dia inexistente no calendario. | Aprovado |
| 73 | Estadia 01 a 04 dezembro: diarias | 3 | 3 | Aprovado |
| 74 | Estadia ocupa quarto 201 | 1 | 1 | Aprovado |
| 75 | Quarto ocupado mesmo em periodo diferente | Rejeitar ocupado | Quarto ocupado, sem capacidade ou com conflito no periodo. | Aprovado |
| 76 | Pontos da primeira estadia ativa | 30 | 30 | Aprovado |
| 77 | Baixa 3 diarias de 150 reais | 45000 | 45000 | Aprovado |
| 78 | Quarto desocupado apos baixa | 0 | 0 | Aprovado |
| 79 | Estadia marcada finalizada | 1 | 1 | Aprovado |
| 80 | Baixa repetida | Rejeitar ja finalizada | Estadia ja finalizada. | Aprovado |
| 81 | Baixa codigo inexistente | Rejeitar inexistente | Estadia inexistente. | Aprovado |
| 82 | Conflito historico 01/12/2025 a 04/12/2025 | Rejeitar conflito | Quarto ocupado, sem capacidade ou com conflito no periodo. | Aprovado |
| 83 | Conflito historico 02/12/2025 a 03/12/2025 | Rejeitar conflito | Quarto ocupado, sem capacidade ou com conflito no periodo. | Aprovado |
| 84 | Conflito historico 30/11/2025 a 05/12/2025 | Rejeitar conflito | Quarto ocupado, sem capacidade ou com conflito no periodo. | Aprovado |
| 85 | Conflito historico 30/11/2025 a 02/12/2025 | Rejeitar conflito | Quarto ocupado, sem capacidade ou com conflito no periodo. | Aprovado |
| 86 | Conflito historico 03/12/2025 a 05/12/2025 | Rejeitar conflito | Quarto ocupado, sem capacidade ou com conflito no periodo. | Aprovado |
| 87 | Periodo adjacente apos baixa: novo codigo | 2 | 2 | Aprovado |
| 88 | Pontos acumulados 3 + 2 diarias | 50 | 50 | Aprovado |
| 89 | Consulta duas estadias cliente | 2 | 2 | Aprovado |
| 90 | Baixa segunda estadia 2 diarias | 30000 | 30000 | Aprovado |
| 91 | Periodo separado no mesmo quarto | 3 | 3 | Aprovado |
| 92 | Pontos acumulados 6 diarias | 60 | 60 | Aprovado |
| 93 | Fidelidade cliente inexistente | Rejeitar inexistente | Cliente inexistente. | Aprovado |
| 94 | Integridade quarto inexistente na estadia | Rejeitar inexistente | Referencia de estadia inexistente. | Aprovado |
| 95 | Integridade status desocupado com estadia ativa | Rejeitar inconsistente | Status do quarto inconsistente. | Aprovado |
| 96 | Selecao automatica menor capacidade e menor numero | 300 | 300 | Aprovado |
| 97 | Reabrir: nome UTF-8 | João & Ana | João & Ana | Aprovado |
| 98 | Reabrir: endereco UTF-8 | Praça da Sé, 42 | Praça da Sé, 42 | Aprovado |
| 99 | Reabrir: salario | 234567 | 234567 | Aprovado |
| 100 | Reabrir: quarto ocupado | 1 | 1 | Aprovado |
| 101 | Reabrir: diarias | 2 | 2 | Aprovado |
| 102 | Reabrir: pontos | 20 | 20 | Aprovado |
| 103 | Codigo automatico apos reabrir | 2 | 2 | Aprovado |
| 104 | Baixa apos reabrir 2 vezes 12345 | 24690 | 24690 | Aprovado |
| 105 | Reabrir apos baixa: finalizada | 1 | 1 | Aprovado |
| 106 | Reabrir apos baixa: desocupado | 0 | 0 | Aprovado |
| 107 | Reabrir e repetir baixa | Rejeitar ja finalizada | Estadia ja finalizada. | Aprovado |
| 108 | Transacao temporaria incompleta e ignorada | 2 | 2 | Aprovado |
| 109 | Arquivo clientes ausente | Rejeitar  | Arquivo ausente ou inacessivel: C:\Users\Gabriel\AppData\Local\Temp\hotel-teste-1797334138381561900-5\0000000000000006\clientes.dat | Aprovado |
| 110 | Arquivo clientes vazio | Rejeitar  | Arquivo vazio ou truncado: C:\Users\Gabriel\AppData\Local\Temp\hotel-teste-1797334138395940200-6\0000000000000006\clientes.dat | Aprovado |
| 111 | Arquivo estadias truncado | Rejeitar  | Arquivo binario truncado. | Aprovado |
| 112 | Bytes extras no arquivo quartos | Rejeitar  | Bytes inesperados ao final do arquivo. | Aprovado |
| 113 | Tamanho de string malformado | Rejeitar  | Tamanho de texto corrompido. | Aprovado |
| 114 | Falha de gravacao por diretorio ocupado por arquivo | Rejeitar  | filesystem error: cannot create directories: Not a directory [C:\Users\Gabriel\AppData\Local\Temp\hotel-teste-1797334138489488400-10\arquivo] | Aprovado |
| 115 | Falha de gravacao nao altera memoria | 0 | 0 | Aprovado |
| 116 | Arquivo com codigo duplicado rejeitado ao carregar | Rejeitar duplicado | Codigo de cliente duplicado. | Aprovado |
| 117 | Terminal: texto abc tratado como numero invalido | 1 | 1 | Aprovado |
| 118 | Terminal: opcao zero rejeitada | 1 | 1 | Aprovado |
| 119 | Terminal: nome vazio solicitado novamente | 1 | 1 | Aprovado |
| 120 | Terminal: salario negativo solicitado novamente | 1 | 1 | Aprovado |
| 121 | Terminal: cadastro cliente | 1 | 1 | Aprovado |
| 122 | Terminal: cadastro funcionario | 1 | 1 | Aprovado |
| 123 | Terminal: cadastro quarto | 1 | 1 | Aprovado |
| 124 | Terminal: pesquisa cliente exibe endereco | 1 | 1 | Aprovado |
| 125 | Terminal: pesquisa funcionario exibe salario | 1 | 1 | Aprovado |
| 126 | Terminal: consulta estadia exibe diarias | 1 | 1 | Aprovado |
| 127 | Terminal: pontos 3 diarias | 1 | 1 | Aprovado |
| 128 | Terminal: comprovante total 3 vezes 150,25 | 1 | 1 | Aprovado |
| 129 | Terminal: rejeita baixa repetida | 1 | 1 | Aprovado |
| 130 | Terminal: opcao 14 encerra | 1 | 1 | Aprovado |
| 131 | Terminal: dados permanecem apos reabrir | 1 | 1 | Aprovado |
| 132 | EOF durante cadastro: sem cliente parcial | 1 | 1 | Aprovado |
| 133 | EOF encerra com mensagem | 1 | 1 | Aprovado |

Total: 133. Falhas: 0.
