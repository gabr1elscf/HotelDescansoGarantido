#include "hotel.h"
#include "integridade.h"

namespace hotel {
int Hotel::cadastrarCliente(std::string nome, std::string endereco, std::string telefone) {
    Cliente c{proximoCodigo(dados.clientes),limpar(nome),limpar(endereco),limpar(telefone)};
    validar(c);
    for (const auto& existente:dados.clientes)
        exigir(normalizar(c.nome)!=normalizar(existente.nome) || normalizar(c.telefone)!=normalizar(existente.telefone),"Cliente ja cadastrado com esse nome e telefone.");
    auto novos=dados;
    novos.clientes.push_back(c);
    confirmar(std::move(novos));
    return c.codigo;
}
}
