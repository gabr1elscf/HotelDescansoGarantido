# Planejamento do produto

Objetivo: centralizar os registros e impedir duas hospedagens conflitantes.

Backlog: cadastros, datas, armazenamento binário, disponibilidade, estadias,
baixa, consultas, fidelidade, terminal, testes e documentação.

Critério de conclusão: compilar em C++17, executar os testes, conferir a
persistência e validar a interface pelo terminal.

## Organização por sprints

As sprints abaixo organizam o trabalho individual. Não representam reuniões
ou participação de uma equipe que não ocorreu.

| Sprint | Objetivo | Entrega e revisão |
| --- | --- | --- |
| 1 | Fundamentos e cadastros | Modelos, validações, calendário, serialização, persistência, integridade, clientes e funcionários. |
| 2 | Operação hoteleira | Quartos, disponibilidade, registro, baixa, consultas, fidelidade e integração com o terminal. |
| 3 | Integração e qualidade | Menu principal, testes de regras e arquivos, fluxo do terminal, documentação e entrega. |

## Backlog e critérios de aceitação

| História | Critério de aceitação | Estado |
| --- | --- | --- |
| Como recepcionista, quero registrar clientes | Código único, campos obrigatórios e bloqueio de duplicidade | Implementada e testada |
| Como gerente, quero registrar funcionários | Nome, telefone, cargo e salário válido | Implementada e testada |
| Como recepcionista, quero gerenciar quartos | Número único, capacidade positiva e diária não negativa | Implementada e testada |
| Como recepcionista, quero registrar estadias | Cliente existente, datas válidas, quarto adequado e sem conflitos | Implementada e testada |
| Como recepcionista, quero realizar a baixa | Total correto, liberação de quarto e impedimento de repetição | Implementada e testada |
| Como gerente, quero consultar registros | Pesquisa por nome ou código e listagens completas | Implementada e testada |
| Como cliente, quero consultar minha fidelidade | Soma de 10 pontos por diária de todas as estadias | Implementada e testada |
| Como operador, quero preservar os registros | Reabertura mantém cadastros, ocupação, baixas e pontos | Implementada e testada |

## Revisão e retrospectiva

- O status de ocupação foi combinado ao histórico de períodos, conforme a
  regra explícita do enunciado. A limitação de uma estadia ativa por quarto
  está explicada no README.
- A gravação dos quatro arquivos em uma única versão evita publicar somente
  metade de uma alteração de estadia e quarto.
- Os testes detectaram colisão entre o nome de um cabeçalho de testes e o de
  produção. Os arquivos de casos foram renomeados e a suíte passou.
- Melhoria futura: controle de acesso simultâneo, compactação das versões e
  busca Unicode completa. Esses recursos não integram a entrega atual.
