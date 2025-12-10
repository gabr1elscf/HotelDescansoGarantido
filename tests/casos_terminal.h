#pragma once
#include "suporte.h"
#include "terminal.h"

inline void testarTerminal() {
    using namespace hotel; using namespace teste;
    Pasta p; Hotel h(p.caminho);
    std::istringstream entrada(
        "abc\n0\n1\n\nAna\nRua A\n73\n"
        "2\nJoao\n74\nRecepcionista\n-1\n2000,50\n"
        "3\n101\n2\n150,25\n"
        "4\n1\n2\n01/12/2025\n04/12/2025\n"
        "6\nana\n7\n1\n8\nAna\n9\nAna\n10\n11\n12\n13\n"
        "5\n1\n5\n1\n14\n");
    std::ostringstream saida;
    Terminal(h,entrada,saida).executar();
    auto contem=[&](const std::string& descricao, const std::string& texto) {
        igual(descricao,saida.str().find(texto)!=std::string::npos,true);
    };
    contem("Terminal: texto abc tratado como numero invalido","Numero inteiro invalido");
    contem("Terminal: opcao zero rejeitada","Opcao invalida");
    contem("Terminal: nome vazio solicitado novamente","Nome obrigatorio");
    contem("Terminal: salario negativo solicitado novamente","Valor invalido");
    contem("Terminal: cadastro cliente","Cliente cadastrado. Codigo: 1");
    contem("Terminal: cadastro funcionario","Funcionario cadastrado. Codigo: 1");
    contem("Terminal: cadastro quarto","Quarto cadastrado como desocupado");
    contem("Terminal: pesquisa cliente exibe endereco","Endereco: Rua A");
    contem("Terminal: pesquisa funcionario exibe salario","Salario: R$ 2000,50");
    contem("Terminal: consulta estadia exibe diarias","Diarias: 3");
    contem("Terminal: pontos 3 diarias","Pontos acumulados: 30");
    contem("Terminal: comprovante total 3 vezes 150,25","Total a pagar: R$ 450,75");
    contem("Terminal: rejeita baixa repetida","Estadia ja finalizada");
    contem("Terminal: opcao 14 encerra","Sistema encerrado");
    igual("Terminal: dados permanecem apos reabrir",Hotel(p.caminho).registros().estadias.at(0).finalizada,true);
    std::istringstream incompleta("1\nBia\nRua B\n");
    std::ostringstream fim;
    Terminal(h,incompleta,fim).executar();
    igual("EOF durante cadastro: sem cliente parcial",h.registros().clientes.size(),std::size_t(1));
    igual("EOF encerra com mensagem",fim.str().find("Entrada encerrada")!=std::string::npos,true);
}
