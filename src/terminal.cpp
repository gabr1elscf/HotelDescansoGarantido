#include "terminal.h"

namespace hotel {
void Terminal::executar() {
    try {
        for (;;) {
            saida<<"\n=== HOTEL DESCANSO GARANTIDO | Itacare - BA ===\n"
                 <<"Check-in: 14h | Check-out: 12h\n"
                 <<" 1. Cadastrar cliente\n 2. Cadastrar funcionario\n 3. Cadastrar quarto\n"
                 <<" 4. Cadastrar estadia\n 5. Dar baixa em estadia\n 6. Pesquisar cliente\n"
                 <<" 7. Pesquisar funcionario\n 8. Consultar estadias de cliente\n"
                 <<" 9. Consultar pontos de fidelidade\n10. Listar clientes\n"
                 <<"11. Listar funcionarios\n12. Listar quartos\n13. Listar estadias\n14. Sair\n";
            try {
                int opcao=lerInteiro("Opcao");
                if (opcao==14) { saida<<"Sistema encerrado.\n"; return; }
                if (opcao>=1 && opcao<=3) cadastrar(opcao);
                else if (opcao==4 || opcao==5) hospedagem(opcao);
                else if (opcao>=6 && opcao<=13) consultar(opcao);
                else saida<<"Opcao invalida. Escolha de 1 a 14.\n";
            } catch (const std::exception& e) { saida<<"Erro: "<<e.what()<<'\n'; }
        }
    } catch (const FimEntrada&) { saida<<"\nEntrada encerrada. Dados confirmados foram preservados.\n"; }
}
}
