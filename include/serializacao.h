#pragma once
#include "binario.h"

namespace hotel::binario {
void gravar(std::ostream&, const Cliente&);
void gravar(std::ostream&, const Funcionario&);
void gravar(std::ostream&, const Quarto&);
void gravar(std::ostream&, const Estadia&);
void carregar(std::istream&, Cliente&);
void carregar(std::istream&, Funcionario&);
void carregar(std::istream&, Quarto&);
void carregar(std::istream&, Estadia&);
}
