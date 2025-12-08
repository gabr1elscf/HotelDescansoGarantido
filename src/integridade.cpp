#include "integridade.h"
#include <algorithm>
#include <set>

namespace hotel {
void validar(const Cliente& c) {
    exigir(c.codigo>0,"Codigo de cliente invalido.");
    obrigatorio(c.nome,"Nome"); obrigatorio(c.endereco,"Endereco"); obrigatorio(c.telefone,"Telefone");
}
void validar(const Funcionario& f) {
    exigir(f.codigo>0,"Codigo de funcionario invalido.");
    obrigatorio(f.nome,"Nome"); obrigatorio(f.telefone,"Telefone"); obrigatorio(f.cargo,"Cargo");
    exigir(f.salario>=0 && f.salario<=99999999999LL,"Salario fora do intervalo permitido.");
}
void validar(const Quarto& q) {
    exigir(q.numero>0,"Numero do quarto deve ser positivo.");
    exigir(q.capacidade>0,"Capacidade deve ser positiva.");
    exigir(q.diaria>=0 && q.diaria<=99999999999LL,"Diaria fora do intervalo permitido.");
}
void validarIntegridade(const Dados& d) {
    std::set<int> clientes,funcionarios,quartos,estadias;
    std::set<std::string> identidades;
    for (const auto& c:d.clientes) {
        validar(c); exigir(clientes.insert(c.codigo).second,"Codigo de cliente duplicado.");
        // Par nome/telefone define duplicidade cadastral; homonimos sao permitidos.
        exigir(identidades.insert(normalizar(c.nome)+"\n"+normalizar(c.telefone)).second,"Cliente duplicado.");
    }
    identidades.clear();
    for (const auto& f:d.funcionarios) {
        validar(f); exigir(funcionarios.insert(f.codigo).second,"Codigo de funcionario duplicado.");
        exigir(identidades.insert(normalizar(f.nome)+"\n"+normalizar(f.telefone)).second,"Funcionario duplicado.");
    }
    for (const auto& q:d.quartos) { validar(q); exigir(quartos.insert(q.numero).second,"Quarto duplicado."); }
    for (const auto& e:d.estadias) {
        exigir(e.codigo>0 && estadias.insert(e.codigo).second,"Codigo de estadia invalido ou duplicado.");
        exigir(clientes.count(e.cliente) && quartos.count(e.quarto),"Referencia de estadia inexistente.");
        exigir(e.diarias==contarDiarias(e.entrada,e.saida),"Diarias inconsistentes.");
        auto q=std::find_if(d.quartos.begin(),d.quartos.end(),[&](const Quarto& v){return v.numero==e.quarto;});
        exigir(e.hospedes>0 && e.hospedes<=q->capacidade,"Hospedes inconsistentes.");
        exigir(e.tarifa==q->diaria,"Tarifa inconsistente.");
    }
    for (const auto& q:d.quartos) {
        int ativas=0;
        for (std::size_t i=0;i<d.estadias.size();++i) {
            const auto& e=d.estadias[i];
            if (e.quarto!=q.numero) continue;
            if (!e.finalizada) ++ativas;
            for (std::size_t j=i+1;j<d.estadias.size();++j) {
                const auto& outra=d.estadias[j];
                exigir(outra.quarto!=q.numero || !sobrepoe(e.entrada,e.saida,outra.entrada,outra.saida),"Historico com estadias conflitantes.");
            }
        }
        exigir(ativas<=1 && q.ocupado==(ativas==1),"Status do quarto inconsistente.");
    }
}
}
