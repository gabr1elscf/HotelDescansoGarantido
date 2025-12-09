#include "hotel.h"
#include "validacoes.h"
#include <algorithm>

namespace hotel {
namespace {
template<class T> std::vector<T> pesquisar(const std::vector<T>& lista, const std::string& termo) {
    obrigatorio(termo,"Pesquisa");
    auto t=normalizar(termo);
    bool codigo=std::all_of(t.begin(),t.end(),[](char c){return c>='0' && c<='9';});
    int id=codigo?inteiro(t):0;
    std::vector<T> encontrados;
    for (const auto& v:lista)
        if (codigo ? v.codigo==id : normalizar(v.nome).find(t)!=std::string::npos) encontrados.push_back(v);
    return encontrados;
}
}
std::vector<Cliente> Hotel::pesquisarClientes(const std::string& termo) const { return pesquisar(dados.clientes,termo); }
std::vector<Funcionario> Hotel::pesquisarFuncionarios(const std::string& termo) const { return pesquisar(dados.funcionarios,termo); }
std::vector<Estadia> Hotel::estadiasCliente(int cliente) const {
    exigir(std::any_of(dados.clientes.begin(),dados.clientes.end(),[&](const Cliente& c){return c.codigo==cliente;}),"Cliente inexistente.");
    std::vector<Estadia> r;
    for (const auto& e:dados.estadias) if (e.cliente==cliente) r.push_back(e);
    return r;
}
}
