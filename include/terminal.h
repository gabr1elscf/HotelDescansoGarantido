#pragma once
#include "hotel.h"
#include <iostream>

namespace hotel {
class FimEntrada {};
class Terminal {
    Hotel& hotel;
    std::istream& entrada;
    std::ostream& saida;
    std::string ler(const std::string& rotulo);
    int lerInteiro(const std::string& rotulo);
    Dinheiro lerDinheiro(const std::string& rotulo);
    void cadastrar(int opcao);
    void hospedagem(int opcao);
    void consultar(int opcao);
    void exibir(const Cliente&);
    void exibir(const Funcionario&);
    void exibir(const Quarto&);
    void exibir(const Estadia&);
    template<class T> void listar(const std::vector<T>& itens) {
        if (itens.empty()) saida<<"Nenhum registro encontrado.\n";
        for (const auto& v:itens) exibir(v);
    }
public:
    Terminal(Hotel& h, std::istream& e=std::cin, std::ostream& s=std::cout):hotel(h),entrada(e),saida(s) {}
    void executar();
};
}
