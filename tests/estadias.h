#pragma once
#include "suporte.h"
#include "integridade.h"

inline void testarEstadias() {
    using namespace hotel; using namespace teste;
    Pasta p; Hotel h(p.caminho);
    int c=h.cadastrarCliente("Ana","Rua A","73");
    h.cadastrarQuarto(201,2,15000);
    erro("Estadia cliente 999 inexistente",[&]{h.cadastrarEstadia(999,1,"01/12/2025","04/12/2025");},"Cliente inexistente");
    erro("Estadia quarto 999 inexistente",[&]{h.cadastrarEstadia(c,1,"01/12/2025","04/12/2025",999);},"Quarto inexistente");
    erro("Estadia zero hospedes",[&]{h.cadastrarEstadia(c,0,"01/12/2025","04/12/2025");},"positiva");
    erro("Estadia hospedes negativos",[&]{h.cadastrarEstadia(c,-1,"01/12/2025","04/12/2025");},"positiva");
    erro("Estadia 3 hospedes em quarto capacidade 2",[&]{h.cadastrarEstadia(c,3,"01/12/2025","04/12/2025");},"Nenhum quarto");
    erro("Estadia com saida igual",[&]{h.cadastrarEstadia(c,1,"01/12/2025","01/12/2025");},"posterior");
    erro("Estadia com data inexistente",[&]{h.cadastrarEstadia(c,1,"31/11/2025","04/12/2025");},"inexistente");
    int e=h.cadastrarEstadia(c,2,"01/12/2025","04/12/2025");
    igual("Estadia 01 a 04 dezembro: diarias",h.registros().estadias.at(0).diarias,3);
    igual("Estadia ocupa quarto 201",h.registros().quartos.at(0).ocupado,true);
    erro("Quarto ocupado mesmo em periodo diferente",[&]{h.cadastrarEstadia(c,1,"10/12/2025","12/12/2025",201);},"ocupado");
    igual("Pontos da primeira estadia ativa",h.pontos(c),std::int64_t(30));
    igual("Baixa 3 diarias de 150 reais",h.baixarEstadia(e),Dinheiro(45000));
    igual("Quarto desocupado apos baixa",h.registros().quartos.at(0).ocupado,false);
    igual("Estadia marcada finalizada",h.registros().estadias.at(0).finalizada,true);
    erro("Baixa repetida",[&]{h.baixarEstadia(e);},"ja finalizada");
    erro("Baixa codigo inexistente",[&]{h.baixarEstadia(999);},"inexistente");
    for (auto par:{std::pair{"01/12/2025","04/12/2025"},std::pair{"02/12/2025","03/12/2025"},std::pair{"30/11/2025","05/12/2025"},std::pair{"30/11/2025","02/12/2025"},std::pair{"03/12/2025","05/12/2025"}})
        erro(std::string("Conflito historico ")+par.first+" a "+par.second,[&]{h.cadastrarEstadia(c,1,par.first,par.second,201);},"conflito");
    int segunda=h.cadastrarEstadia(c,1,"04/12/2025","06/12/2025",201);
    igual("Periodo adjacente apos baixa: novo codigo",segunda,2);
    igual("Pontos acumulados 3 + 2 diarias",h.pontos(c),std::int64_t(50));
    igual("Consulta duas estadias cliente",h.estadiasCliente(c).size(),std::size_t(2));
    igual("Baixa segunda estadia 2 diarias",h.baixarEstadia(segunda),Dinheiro(30000));
    int terceira=h.cadastrarEstadia(c,1,"20/12/2025","21/12/2025",201);
    igual("Periodo separado no mesmo quarto",terceira,3);
    igual("Pontos acumulados 6 diarias",h.pontos(c),std::int64_t(60));
    erro("Fidelidade cliente inexistente",[&]{h.pontos(999);},"inexistente");
    auto d=h.registros(); d.estadias.at(0).quarto=999;
    erro("Integridade quarto inexistente na estadia",[&]{validarIntegridade(d);},"inexistente");
    d=h.registros(); d.quartos.at(0).ocupado=false;
    erro("Integridade status desocupado com estadia ativa",[&]{validarIntegridade(d);},"inconsistente");
    Pasta outra; Hotel selecao(outra.caminho);
    int id=selecao.cadastrarCliente("Bia","Rua B","74");
    selecao.cadastrarQuarto(301,4,20000); selecao.cadastrarQuarto(302,2,10000); selecao.cadastrarQuarto(300,2,9000);
    selecao.cadastrarEstadia(id,2,"01/01/2026","02/01/2026");
    igual("Selecao automatica menor capacidade e menor numero",selecao.registros().estadias.at(0).quarto,300);
}
