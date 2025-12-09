#include "hotel.h"
#include "validacoes.h"
#include <algorithm>

namespace hotel {
Dinheiro Hotel::baixarEstadia(int codigo) {
    auto novos=dados;
    auto e=std::find_if(novos.estadias.begin(),novos.estadias.end(),[&](const Estadia& v){return v.codigo==codigo;});
    exigir(e!=novos.estadias.end(),"Estadia inexistente.");
    exigir(!e->finalizada,"Estadia ja finalizada.");
    auto q=std::find_if(novos.quartos.begin(),novos.quartos.end(),[&](const Quarto& v){return v.numero==e->quarto;});
    exigir(q!=novos.quartos.end(),"Quarto da estadia inexistente.");
    Dinheiro total=e->tarifa*e->diarias;
    e->finalizada=true;
    q->ocupado=false;
    confirmar(std::move(novos));
    return total;
}
}
