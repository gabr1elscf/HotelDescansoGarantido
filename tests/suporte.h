#pragma once
#include "hotel.h"
#include "validacoes.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <functional>

namespace teste {
inline int total=0, falhas=0;
inline std::ofstream relatorio;
inline void registrar(const std::string& entrada, const std::string& esperado, const std::string& obtido, bool ok) {
    ++total;
    if (!ok) ++falhas;
    std::cout<<(ok?"OK ":"FALHOU ")<<entrada<<" | "<<obtido<<'\n';
    if (relatorio) relatorio<<"| "<<total<<" | "<<entrada<<" | "<<esperado<<" | "<<obtido<<" | "<<(ok?"Aprovado":"Reprovado")<<" |\n";
}
template<class A, class B> void igual(const std::string& entrada, const A& obtido, const B& esperado) {
    std::ostringstream a,b; a<<obtido; b<<esperado;
    registrar(entrada,b.str(),a.str(),obtido==esperado);
}
inline void erro(const std::string& entrada, const std::function<void()>& acao, const std::string& parte="") {
    try { acao(); registrar(entrada,"Rejeitar "+parte,"Aceito",false); }
    catch (const std::exception& e) { registrar(entrada,"Rejeitar "+parte,e.what(),std::string(e.what()).find(parte)!=std::string::npos); }
}
struct Pasta {
    std::filesystem::path caminho;
    Pasta() {
        static int sequencia=0;
        caminho=std::filesystem::temp_directory_path()/("hotel-teste-"+std::to_string(std::chrono::high_resolution_clock::now().time_since_epoch().count())+"-"+std::to_string(++sequencia));
        std::filesystem::create_directories(caminho);
    }
    ~Pasta() { std::error_code ec; std::filesystem::remove_all(caminho,ec); }
};
}
