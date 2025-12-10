#include "casos_validacoes.h"
#include "cadastros.h"
#include "estadias.h"
#include "persistencia.h"
#include "casos_terminal.h"

int main(int argc, char* argv[]) {
    if (argc==2) teste::relatorio.open(argv[1]);
    if (teste::relatorio) teste::relatorio<<"# Resultados dos testes automatizados\n\n| Caso | Entrada / cenario | Saida esperada | Saida obtida | Resultado |\n| --- | --- | --- | --- | --- |\n";
    try { testarValidacoes(); testarCadastros(); testarEstadias(); testarPersistencia(); testarTerminal(); }
    catch (const std::exception& e) { teste::registrar("Excecao inesperada","Sem excecao",e.what(),false); }
    std::cout<<"TOTAL: "<<teste::total<<" | FALHAS: "<<teste::falhas<<'\n';
    if (teste::relatorio) teste::relatorio<<"\nTotal: "<<teste::total<<". Falhas: "<<teste::falhas<<".\n";
    return teste::falhas==0?0:1;
}
