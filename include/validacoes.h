#pragma once
#include "modelos.h"
#include <stdexcept>

namespace hotel {
void exigir(bool condicao, const std::string& mensagem);
std::string limpar(const std::string& texto);
std::string normalizar(const std::string& texto);
void obrigatorio(const std::string& texto, const std::string& campo);
int inteiro(const std::string& texto);
Dinheiro dinheiro(const std::string& texto);
std::string moeda(Dinheiro centavos);
int diaCivil(const std::string& data);
int contarDiarias(const std::string& entrada, const std::string& saida);
bool sobrepoe(const std::string& a, const std::string& b,
              const std::string& c, const std::string& d);
}
