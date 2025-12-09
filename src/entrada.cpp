#include "terminal.h"
#include "validacoes.h"

namespace hotel {
std::string Terminal::ler(const std::string& rotulo) {
    for (;;) {
        saida<<rotulo<<": "<<std::flush;
        std::string valor;
        if (!std::getline(entrada,valor)) throw FimEntrada{};
        valor=limpar(valor);
        try { obrigatorio(valor,rotulo); return valor; }
        catch (const std::exception& e) { saida<<"Erro: "<<e.what()<<'\n'; }
    }
}
int Terminal::lerInteiro(const std::string& rotulo) {
    for (;;) {
        auto valor=ler(rotulo);
        try { return inteiro(valor); }
        catch (const std::exception& e) { saida<<"Erro: "<<e.what()<<'\n'; }
    }
}
Dinheiro Terminal::lerDinheiro(const std::string& rotulo) {
    for (;;) {
        auto valor=ler(rotulo);
        try { return dinheiro(valor); }
        catch (const std::exception& e) { saida<<"Erro: "<<e.what()<<'\n'; }
    }
}
}
