#include "validacoes.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <limits>
#include <sstream>

namespace hotel {
void exigir(bool c, const std::string& m) { if (!c) throw std::runtime_error(m); }
std::string limpar(const std::string& s) {
    auto a = s.find_first_not_of(" \t\r\n");
    return a == std::string::npos ? "" : s.substr(a, s.find_last_not_of(" \t\r\n")-a+1);
}
std::string normalizar(const std::string& s) {
    auto r = limpar(s);
    std::transform(r.begin(), r.end(), r.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return r;
}
void obrigatorio(const std::string& s, const std::string& campo) {
    exigir(!limpar(s).empty(), campo + " obrigatorio.");
    exigir(s.size() <= 4096, campo + " excede 4096 bytes.");
    exigir(std::none_of(s.begin(), s.end(), [](unsigned char c) { return c < 32 || c == 127; }), campo + " contem caracteres de controle.");
}
int inteiro(const std::string& s) {
    auto t = limpar(s);
    exigir(!t.empty(), "Informe um numero inteiro.");
    std::size_t pos = 0;
    long long v;
    try { v = std::stoll(t, &pos); } catch (...) { throw std::runtime_error("Numero inteiro invalido."); }
    exigir(pos == t.size() && v >= std::numeric_limits<int>::min() && v <= std::numeric_limits<int>::max(), "Numero inteiro invalido.");
    return static_cast<int>(v);
}
Dinheiro dinheiro(const std::string& s) {
    auto t = limpar(s);
    std::replace(t.begin(), t.end(), ',', '.');
    auto p = t.find('.');
    auto reais = t.substr(0, p);
    auto centavos = p == std::string::npos ? "" : t.substr(p+1);
    auto digitos = [](const std::string& v) { return std::all_of(v.begin(), v.end(), [](unsigned char c) { return c >= '0' && c <= '9'; }); };
    exigir(!reais.empty() && reais.size() <= 9 && digitos(reais) && digitos(centavos) && centavos.size() <= 2 && (p == std::string::npos || !centavos.empty()), "Valor invalido: use 123,45, sem sinal ou separador de milhar.");
    while (centavos.size() < 2) centavos += '0';
    return std::stoll(reais)*100 + std::stoll(centavos);
}
std::string moeda(Dinheiro v) {
    std::ostringstream s;
    s << "R$ " << v/100 << ',' << std::setfill('0') << std::setw(2) << v%100;
    return s.str();
}
}
