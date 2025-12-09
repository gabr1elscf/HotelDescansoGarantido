#include "terminal.h"

namespace hotel {
void Terminal::cadastrar(int opcao) {
    if (opcao==1) {
        auto nome=ler("Nome"), endereco=ler("Endereco"), telefone=ler("Telefone");
        int codigo=hotel.cadastrarCliente(nome,endereco,telefone);
        saida<<"Cliente cadastrado. Codigo: "<<codigo<<'\n';
    } else if (opcao==2) {
        auto nome=ler("Nome"), telefone=ler("Telefone"), cargo=ler("Cargo");
        auto salario=lerDinheiro("Salario (R$)");
        int codigo=hotel.cadastrarFuncionario(nome,telefone,cargo,salario);
        saida<<"Funcionario cadastrado. Codigo: "<<codigo<<'\n';
    } else {
        int numero=lerInteiro("Numero do quarto"), capacidade=lerInteiro("Capacidade maxima");
        auto diaria=lerDinheiro("Diaria (R$)");
        hotel.cadastrarQuarto(numero,capacidade,diaria);
        saida<<"Quarto cadastrado como desocupado.\n";
    }
}
}
