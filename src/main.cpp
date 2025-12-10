#include "terminal.h"
#include <exception>

int main(int argc, char* argv[]) {
    try {
        if (argc>2) { std::cerr<<"Uso: hotel [diretorio_dos_dados]\n"; return 1; }
        hotel::Hotel sistema(argc==2?argv[1]:"dados");
        hotel::Terminal terminal(sistema);
        terminal.executar();
        return 0;
    } catch (const std::exception& e) {
        std::cerr<<"Nao foi possivel iniciar o sistema: "<<e.what()<<'\n';
        return 1;
    }
}
