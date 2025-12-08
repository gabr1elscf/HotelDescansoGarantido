#include "validacoes.h"
#include <algorithm>

namespace hotel {
int diaCivil(const std::string& s) {
    exigir(s.size() == 10 && s[2] == '/' && s[5] == '/', "Data invalida: use DD/MM/AAAA.");
    for (std::size_t i = 0; i < s.size(); ++i)
        if (i != 2 && i != 5) exigir(s[i] >= '0' && s[i] <= '9', "Data invalida.");
    int d = inteiro(s.substr(0,2)), m = inteiro(s.substr(3,2)), a = inteiro(s.substr(6,4));
    exigir(a >= 1900 && a <= 9999 && m >= 1 && m <= 12, "Data fora do intervalo 1900 a 9999.");
    int dias[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (a%4 == 0 && (a%100 != 0 || a%400 == 0)) dias[1] = 29;
    exigir(d >= 1 && d <= dias[m-1], "Dia inexistente no calendario.");
    // Dias gregorianos desde uma origem fixa, sem fuso horario ou horario de verao.
    int total = 365*(a-1)+(a-1)/4-(a-1)/100+(a-1)/400;
    for (int i = 1; i < m; ++i) total += dias[i-1];
    return total+d;
}
int contarDiarias(const std::string& e, const std::string& s) {
    int n = diaCivil(s)-diaCivil(e);
    exigir(n > 0, "Saida deve ser posterior a entrada.");
    return n;
}
bool sobrepoe(const std::string& a, const std::string& b, const std::string& c, const std::string& d) {
    return diaCivil(a) < diaCivil(d) && diaCivil(c) < diaCivil(b);
}
}
