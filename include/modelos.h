#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace hotel {
using Dinheiro = std::int64_t; // Centavos: evita arredondamento de ponto flutuante.
struct Cliente { int codigo{}; std::string nome, endereco, telefone; };
struct Funcionario { int codigo{}; std::string nome, telefone, cargo; Dinheiro salario{}; };
struct Quarto { int numero{}, capacidade{}; Dinheiro diaria{}; bool ocupado{}; };
struct Estadia {
    int codigo{};
    std::string entrada, saida; // DD/MM/AAAA; check-in 14h, check-out 12h.
    int diarias{}, cliente{}, quarto{}, hospedes{};
    bool finalizada{};
    Dinheiro tarifa{}; // Valor contratado, preservado para o histórico.
};
struct Dados {
    std::vector<Cliente> clientes;
    std::vector<Funcionario> funcionarios;
    std::vector<Quarto> quartos;
    std::vector<Estadia> estadias;
};
}
