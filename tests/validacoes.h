#pragma once
#include "suporte.h"

inline void testarValidacoes() {
    using namespace hotel; using namespace teste;
    igual("Diarias 28/02/2024 a 01/03/2024 (bissexto)",contarDiarias("28/02/2024","01/03/2024"),2);
    igual("Diarias 28/02/2025 a 01/03/2025",contarDiarias("28/02/2025","01/03/2025"),1);
    igual("Virada do ano 31/12/2025 a 02/01/2026",contarDiarias("31/12/2025","02/01/2026"),2);
    igual("Seculo bissexto 28/02/2000 a 01/03/2000",contarDiarias("28/02/2000","01/03/2000"),2);
    for (auto data:{"29/02/2025","29/02/1900","31/04/2025","00/01/2025","01/13/2025","1/01/2025","01-01-2025","ab/cd/efgh","01/01/1899"})
        erro(std::string("Data ")+data,[&]{diaCivil(data);});
    erro("Entrada igual a saida 01/01/2025",[]{contarDiarias("01/01/2025","01/01/2025");},"posterior");
    erro("Saida anterior 01/01/2025 a 31/12/2024",[]{contarDiarias("01/01/2025","31/12/2024");},"posterior");
    igual("Periodos adjacentes [01,03) e [03,05)",sobrepoe("01/01/2025","03/01/2025","03/01/2025","05/01/2025"),false);
    igual("Contencao [01,10) e [03,05)",sobrepoe("01/01/2025","10/01/2025","03/01/2025","05/01/2025"),true);
    igual("Valor 123,45 em centavos",dinheiro("123,45"),12345);
    igual("Valor 0",dinheiro("0"),0);
    igual("Valor 2.5",dinheiro("2.5"),250);
    igual("Formatar 250 centavos",moeda(250),std::string("R$ 2,50"));
    for (auto valor:{"-1","nan","1,234","1.000,00","12x","","9999999999","1."})
        erro(std::string("Valor invalido '")+valor+"'",[&]{dinheiro(valor);});
    igual("Inteiro com espacos",inteiro(" 42 "),42);
    for (auto n:{"1x","2147483648","","1.5"}) erro(std::string("Inteiro invalido '")+n+"'",[&]{inteiro(n);});
    erro("Campo obrigatorio com espacos",[]{obrigatorio("  ","Nome");},"obrigatorio");
    erro("Campo com 4097 bytes",[]{obrigatorio(std::string(4097,'x'),"Nome");},"4096");
}
