#include "hotel.h"
#include "validacoes.h"
#include <algorithm>

namespace hotel {
bool Hotel::disponivel(int numero, int hospedes, const std::string& entrada, const std::string& saida) const {
    exigir(hospedes>0,"Quantidade de hospedes deve ser positiva.");
    contarDiarias(entrada,saida);
    auto q=std::find_if(dados.quartos.begin(),dados.quartos.end(),[&](const Quarto& v){return v.numero==numero;});
    exigir(q!=dados.quartos.end(),"Quarto inexistente.");
    if (q->ocupado || q->capacidade<hospedes) return false;
    // Inclui estadias finalizadas para impedir sobreposicao retroativa no historico.
    for (const auto& e:dados.estadias)
        if (e.quarto==numero && sobrepoe(entrada,saida,e.entrada,e.saida)) return false;
    return true;
}
}
