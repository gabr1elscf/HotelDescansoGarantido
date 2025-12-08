#pragma once
#include "modelos.h"
#include "validacoes.h"
#include <limits>

namespace hotel {
template<class T> int proximoCodigo(const std::vector<T>& lista) {
    int maior=0;
    for (const auto& v:lista) if (v.codigo>maior) maior=v.codigo;
    exigir(maior<std::numeric_limits<int>::max(),"Limite de codigos atingido.");
    return maior+1;
}
void validar(const Cliente&);
void validar(const Funcionario&);
void validar(const Quarto&);
void validarIntegridade(const Dados&);
}
