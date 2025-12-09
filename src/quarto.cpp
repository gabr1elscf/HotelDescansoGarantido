#include "hotel.h"
#include "integridade.h"

namespace hotel {
void Hotel::cadastrarQuarto(int numero, int capacidade, Dinheiro diaria) {
    Quarto q{numero,capacidade,diaria,false};
    validar(q);
    for (const auto& existente:dados.quartos)
        exigir(existente.numero!=numero,"Numero de quarto ja cadastrado.");
    auto novos=dados;
    novos.quartos.push_back(q);
    confirmar(std::move(novos));
}
}
