#include "arquivos.h"
#include "serializacao.h"
#include <algorithm>
#include <iomanip>
#include <sstream>

namespace hotel {
namespace fs = std::filesystem;
namespace {
std::vector<fs::path> versoes(const fs::path& pasta) {
    std::vector<fs::path> r;
    if (!fs::exists(pasta)) return r;
    for (const auto& e : fs::directory_iterator(pasta)) {
        auto n=e.path().filename().string();
        if (e.is_directory() && n.size()==16 && std::all_of(n.begin(),n.end(),[](char c){ return c>='0' && c<='9'; })) r.push_back(e.path());
    }
    std::sort(r.begin(),r.end());
    return r;
}
template<class T> void salvarLista(const fs::path& p, const std::vector<T>& lista, std::uint32_t tipo) {
    exigir(lista.size() <= 1000000, "Limite de registros atingido.");
    std::ofstream a(p,std::ios::binary|std::ios::trunc);
    exigir(bool(a),"Nao foi possivel abrir " + p.string());
    binario::escrever<std::uint32_t>(a,0x48444731); // HDG1
    binario::escrever(a,tipo);
    binario::escrever<std::uint32_t>(a,static_cast<std::uint32_t>(lista.size()));
    for (const auto& v : lista) binario::gravar(a,v);
    a.flush(); exigir(bool(a),"Falha ao descarregar arquivo.");
    a.close(); exigir(!a.fail(),"Falha ao fechar arquivo.");
}
template<class T> void lerLista(const fs::path& p, std::vector<T>& lista, std::uint32_t tipo) {
    std::ifstream a(p,std::ios::binary);
    exigir(bool(a),"Arquivo ausente ou inacessivel: " + p.string());
    a.seekg(0,std::ios::end);
    auto tamanho=a.tellg();
    a.seekg(0,std::ios::beg);
    exigir(tamanho>=12,"Arquivo vazio ou truncado: " + p.string());
    exigir(binario::ler<std::uint32_t>(a)==0x48444731 && binario::ler<std::uint32_t>(a)==tipo,"Formato binario desconhecido.");
    auto n=binario::ler<std::uint32_t>(a);
    exigir(n<=1000000 && n<=static_cast<std::uint64_t>(tamanho)/4,"Contagem de registros corrompida.");
    for (std::uint32_t i=0;i<n;++i) { T v; binario::carregar(a,v); lista.push_back(v); }
    exigir(a.peek()==std::char_traits<char>::eof(),"Bytes inesperados ao final do arquivo.");
}
}
Arquivos::Arquivos(fs::path p):pasta(std::move(p)) {}
Dados Arquivos::ler() const {
    Dados d;
    auto v=versoes(pasta);
    if (v.empty()) return d;
    auto p=v.back();
    lerLista(p/"clientes.dat",d.clientes,1);
    lerLista(p/"funcionarios.dat",d.funcionarios,2);
    lerLista(p/"quartos.dat",d.quartos,3);
    lerLista(p/"estadias.dat",d.estadias,4);
    return d;
}
void Arquivos::salvar(const Dados& d) const {
    fs::create_directories(pasta);
    auto v=versoes(pasta);
    auto numero=v.empty()?1ULL:std::stoull(v.back().filename().string())+1;
    exigir(numero<=9999999999999999ULL,"Limite de versoes atingido.");
    std::ostringstream s; s<<std::setfill('0')<<std::setw(16)<<numero;
    auto destino=pasta/s.str();
    auto temporario=pasta/(s.str()+".tmp");
    // Um temporario abandonado e reutilizado; so diretorios numericos sao lidos.
    fs::create_directories(temporario);
    salvarLista(temporario/"clientes.dat",d.clientes,1);
    salvarLista(temporario/"funcionarios.dat",d.funcionarios,2);
    salvarLista(temporario/"quartos.dat",d.quartos,3);
    salvarLista(temporario/"estadias.dat",d.estadias,4);
    fs::rename(temporario,destino); // Publica os quatro arquivos juntos.
}
}
