#include "hotel.h"
#include "integridade.h"

namespace hotel {
int Hotel::cadastrarFuncionario(std::string nome, std::string telefone, std::string cargo, Dinheiro salario) {
    Funcionario f{proximoCodigo(dados.funcionarios),limpar(nome),limpar(telefone),limpar(cargo),salario};
    validar(f);
    for (const auto& existente:dados.funcionarios)
        exigir(normalizar(f.nome)!=normalizar(existente.nome) || normalizar(f.telefone)!=normalizar(existente.telefone),"Funcionario ja cadastrado com esse nome e telefone.");
    auto novos=dados;
    novos.funcionarios.push_back(f);
    confirmar(std::move(novos));
    return f.codigo;
}
}
