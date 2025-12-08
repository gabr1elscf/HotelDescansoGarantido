#pragma once
#include "arquivos.h"

namespace hotel {
class Hotel {
    Arquivos arquivos;
    Dados dados;
    void confirmar(Dados novos);
public:
    explicit Hotel(const std::filesystem::path& pasta);
    const Dados& registros() const { return dados; }
    int cadastrarCliente(std::string nome, std::string endereco, std::string telefone);
    int cadastrarFuncionario(std::string nome, std::string telefone, std::string cargo, Dinheiro salario);
    void cadastrarQuarto(int numero, int capacidade, Dinheiro diaria);
    bool disponivel(int quarto, int hospedes, const std::string& entrada, const std::string& saida) const;
    int cadastrarEstadia(int cliente, int hospedes, const std::string& entrada, const std::string& saida, int quarto=0);
    Dinheiro baixarEstadia(int codigo);
    std::vector<Cliente> pesquisarClientes(const std::string& termo) const;
    std::vector<Funcionario> pesquisarFuncionarios(const std::string& termo) const;
    std::vector<Estadia> estadiasCliente(int cliente) const;
    std::int64_t pontos(int cliente) const;
};
}
