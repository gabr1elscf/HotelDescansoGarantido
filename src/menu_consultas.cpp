#include "terminal.h"
#include "validacoes.h"

namespace hotel {
void Terminal::exibir(const Cliente& c) {
    saida<<"Cliente #"<<c.codigo<<" | "<<c.nome<<" | Endereco: "<<c.endereco<<" | Telefone: "<<c.telefone<<'\n';
}
void Terminal::exibir(const Funcionario& f) {
    saida<<"Funcionario #"<<f.codigo<<" | "<<f.nome<<" | Telefone: "<<f.telefone<<" | Cargo: "<<f.cargo<<" | Salario: "<<moeda(f.salario)<<'\n';
}
void Terminal::exibir(const Quarto& q) {
    saida<<"Quarto "<<q.numero<<" | Capacidade: "<<q.capacidade<<" | Diaria: "<<moeda(q.diaria)<<" | "<<(q.ocupado?"Ocupado":"Desocupado")<<'\n';
}
void Terminal::exibir(const Estadia& e) {
    saida<<"Estadia #"<<e.codigo<<" | Cliente #"<<e.cliente<<" | Quarto "<<e.quarto
         <<" | Entrada: "<<e.entrada<<" 14h | Saida: "<<e.saida<<" 12h | Diarias: "<<e.diarias
         <<" | Hospedes: "<<e.hospedes<<" | "<<(e.finalizada?"Finalizada":"Ativa")
         <<" | Diaria: "<<moeda(e.tarifa)<<" | Total: "<<moeda(e.tarifa*e.diarias)<<'\n';
}
void Terminal::consultar(int opcao) {
    if (opcao==6) listar(hotel.pesquisarClientes(ler("Nome ou codigo do cliente")));
    else if (opcao==7) listar(hotel.pesquisarFuncionarios(ler("Nome ou codigo do funcionario")));
    else if (opcao==8 || opcao==9) {
        auto clientes=hotel.pesquisarClientes(ler("Nome ou codigo do cliente"));
        if (clientes.empty()) saida<<"Nenhum registro encontrado.\n";
        for (const auto& c:clientes) {
            exibir(c);
            if (opcao==8) listar(hotel.estadiasCliente(c.codigo));
            else saida<<"Pontos acumulados: "<<hotel.pontos(c.codigo)<<'\n';
        }
    } else if (opcao==10) listar(hotel.registros().clientes);
    else if (opcao==11) listar(hotel.registros().funcionarios);
    else if (opcao==12) listar(hotel.registros().quartos);
    else if (opcao==13) listar(hotel.registros().estadias);
}
}
