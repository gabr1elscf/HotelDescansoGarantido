#pragma once
#include "suporte.h"
#include "integridade.h"

inline void testarCadastros() {
    using namespace hotel; using namespace teste;
    Pasta p; Hotel h(p.caminho);
    igual("Base nova: clientes",h.registros().clientes.size(),std::size_t(0));
    int a=h.cadastrarCliente(" Ana Silva ","Rua A, 10","73999990000");
    int b=h.cadastrarCliente("Bruno","Rua B","73988880000");
    igual("Primeiro cliente Ana",a,1); igual("Segundo cliente Bruno",b,2);
    erro("Cliente duplicado ANA SILVA e mesmo telefone",[&]{h.cadastrarCliente("ANA SILVA","Outro endereco","73999990000");},"ja cadastrado");
    erro("Cliente com nome vazio",[&]{h.cadastrarCliente(" ","Rua A","73");},"obrigatorio");
    erro("Cliente com endereco vazio",[&]{h.cadastrarCliente("Caio"," ","73");},"obrigatorio");
    erro("Cliente com telefone vazio",[&]{h.cadastrarCliente("Caio","Rua A","");},"obrigatorio");
    igual("Pesquisa cliente por codigo 1",h.pesquisarClientes("1").at(0).nome,std::string("Ana Silva"));
    igual("Pesquisa cliente parcial sILvA",h.pesquisarClientes("sILvA").size(),std::size_t(1));
    igual("Pesquisa cliente inexistente",h.pesquisarClientes("999").size(),std::size_t(0));
    igual("Endereco preservado",h.pesquisarClientes("1").at(0).endereco,std::string("Rua A, 10"));
    igual("Telefone preservado",h.pesquisarClientes("1").at(0).telefone,std::string("73999990000"));
    igual("Funcionario Joao salario 200000 centavos",h.cadastrarFuncionario("Joao","73","Recepcionista",200000),1);
    igual("Funcionario Maria codigo seguinte",h.cadastrarFuncionario("Maria","74","Gerente",300000),2);
    erro("Funcionario duplicado JOAO e telefone 73",[&]{h.cadastrarFuncionario("JOAO","73","Outro cargo",10);},"ja cadastrado");
    erro("Funcionario salario -1",[&]{h.cadastrarFuncionario("Jose","75","Gerente",-1);},"Salario");
    erro("Funcionario cargo vazio",[&]{h.cadastrarFuncionario("Jose","75","",100);},"obrigatorio");
    igual("Pesquisa funcionario por codigo",h.pesquisarFuncionarios("1").at(0).salario,Dinheiro(200000));
    igual("Pesquisa funcionario por nome parcial",h.pesquisarFuncionarios("OA").at(0).cargo,std::string("Recepcionista"));
    igual("Pesquisa funcionario inexistente",h.pesquisarFuncionarios("Inexistente").size(),std::size_t(0));
    h.cadastrarQuarto(101,2,15000);
    igual("Quarto 101 inicialmente desocupado",h.registros().quartos.at(0).ocupado,false);
    erro("Quarto 101 duplicado",[&]{h.cadastrarQuarto(101,3,100);},"ja cadastrado");
    erro("Quarto numero zero",[&]{h.cadastrarQuarto(0,2,100);},"positivo");
    erro("Quarto capacidade zero",[&]{h.cadastrarQuarto(102,0,100);},"positiva");
    erro("Quarto diaria negativa",[&]{h.cadastrarQuarto(102,2,-1);},"Diaria");
    auto d=h.registros(); d.clientes.push_back(d.clientes.at(0));
    erro("Integridade: codigo de cliente duplicado",[&]{validarIntegridade(d);},"duplicado");
    d=h.registros(); d.funcionarios.push_back(d.funcionarios.at(0));
    erro("Integridade: codigo de funcionario duplicado",[&]{validarIntegridade(d);},"duplicado");
    igual("Falhas nao criam clientes extras",h.registros().clientes.size(),std::size_t(2));
    igual("Falhas nao criam funcionarios extras",h.registros().funcionarios.size(),std::size_t(2));
}
