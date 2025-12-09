#include "hotel.h"
#include "integridade.h"
#include <algorithm>

namespace hotel {
int Hotel::cadastrarEstadia(int cliente, int hospedes, const std::string& entrada, const std::string& saida, int numero) {
    exigir(std::any_of(dados.clientes.begin(),dados.clientes.end(),[&](const Cliente& c){return c.codigo==cliente;}),"Cliente inexistente.");
    exigir(hospedes>0,"Quantidade de hospedes deve ser positiva.");
    int diarias=contarDiarias(entrada,saida);
    exigir(numero>=0,"Numero de quarto invalido.");
    if (numero!=0) exigir(disponivel(numero,hospedes,entrada,saida),"Quarto ocupado, sem capacidade ou com conflito no periodo.");
    auto novos=dados;
    auto escolhido=novos.quartos.end();
    for (auto q=novos.quartos.begin();q!=novos.quartos.end();++q) {
        if ((numero==0 || q->numero==numero) && disponivel(q->numero,hospedes,entrada,saida)) {
            if (escolhido==novos.quartos.end() || q->capacidade<escolhido->capacidade ||
                (q->capacidade==escolhido->capacidade && q->numero<escolhido->numero)) escolhido=q;
        }
    }
    exigir(escolhido!=novos.quartos.end(),"Nenhum quarto disponivel com capacidade suficiente no periodo.");
    int codigo=proximoCodigo(dados.estadias);
    novos.estadias.push_back({codigo,entrada,saida,diarias,cliente,escolhido->numero,hospedes,false,escolhido->diaria});
    escolhido->ocupado=true;
    confirmar(std::move(novos));
    return codigo;
}
}
