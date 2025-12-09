#include "terminal.h"
#include "validacoes.h"
#include <algorithm>

namespace hotel {
void Terminal::hospedagem(int opcao) {
    if (opcao==4) {
        int cliente=lerInteiro("Codigo do cliente"), hospedes=lerInteiro("Quantidade de hospedes");
        auto e=ler("Entrada (DD/MM/AAAA, 14h)"), s=ler("Saida (DD/MM/AAAA, 12h)");
        int codigo=hotel.cadastrarEstadia(cliente,hospedes,e,s);
        saida<<"Estadia cadastrada com sucesso.\n";
        for (const auto& v:hotel.registros().estadias) if (v.codigo==codigo) exibir(v);
    } else {
        int codigo=lerInteiro("Codigo da estadia para baixa");
        auto total=hotel.baixarEstadia(codigo);
        for (const auto& v:hotel.registros().estadias) if (v.codigo==codigo) exibir(v);
        saida<<"Total a pagar: "<<moeda(total)<<"\nBaixa realizada. Quarto desocupado.\n";
    }
}
}
