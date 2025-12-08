#include "serializacao.h"

namespace hotel::binario {
void gravar(std::ostream& a, const Cliente& c) {
    escrever<std::int32_t>(a,c.codigo); escrever(a,c.nome); escrever(a,c.endereco); escrever(a,c.telefone);
}
void carregar(std::istream& a, Cliente& c) {
    c.codigo=ler<std::int32_t>(a); c.nome=texto(a); c.endereco=texto(a); c.telefone=texto(a);
}
void gravar(std::ostream& a, const Funcionario& f) {
    escrever<std::int32_t>(a,f.codigo); escrever(a,f.nome); escrever(a,f.telefone); escrever(a,f.cargo); escrever(a,f.salario);
}
void carregar(std::istream& a, Funcionario& f) {
    f.codigo=ler<std::int32_t>(a); f.nome=texto(a); f.telefone=texto(a); f.cargo=texto(a); f.salario=ler<Dinheiro>(a);
}
void gravar(std::ostream& a, const Quarto& q) {
    escrever<std::int32_t>(a,q.numero); escrever<std::int32_t>(a,q.capacidade); escrever(a,q.diaria); escrever<std::uint8_t>(a,q.ocupado);
}
static bool booleano(std::istream& a) { auto b=ler<std::uint8_t>(a); exigir(b<=1,"Status binario invalido."); return b!=0; }
void carregar(std::istream& a, Quarto& q) {
    q.numero=ler<std::int32_t>(a); q.capacidade=ler<std::int32_t>(a); q.diaria=ler<Dinheiro>(a); q.ocupado=booleano(a);
}
void gravar(std::ostream& a, const Estadia& e) {
    escrever<std::int32_t>(a,e.codigo); escrever(a,e.entrada); escrever(a,e.saida);
    escrever<std::int32_t>(a,e.diarias); escrever<std::int32_t>(a,e.cliente);
    escrever<std::int32_t>(a,e.quarto); escrever<std::int32_t>(a,e.hospedes);
    escrever<std::uint8_t>(a,e.finalizada); escrever(a,e.tarifa);
}
void carregar(std::istream& a, Estadia& e) {
    e.codigo=ler<std::int32_t>(a); e.entrada=texto(a); e.saida=texto(a);
    e.diarias=ler<std::int32_t>(a); e.cliente=ler<std::int32_t>(a);
    e.quarto=ler<std::int32_t>(a); e.hospedes=ler<std::int32_t>(a);
    e.finalizada=booleano(a); e.tarifa=ler<Dinheiro>(a);
}
}
