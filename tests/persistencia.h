#pragma once
#include "suporte.h"
#include "binario.h"

inline void testarPersistencia() {
    using namespace hotel; using namespace teste;
    namespace fs=std::filesystem;
    Pasta p;
    {
        Hotel h(p.caminho);
        h.cadastrarCliente("João & Ana","Praça da Sé, 42","73 99999-0000");
        h.cadastrarFuncionario("Lúcia","73","Recepção",234567);
        h.cadastrarQuarto(101,2,12345);
        h.cadastrarEstadia(1,2,"28/02/2024","01/03/2024");
    }
    Hotel reaberto(p.caminho);
    igual("Reabrir: nome UTF-8",reaberto.registros().clientes.at(0).nome,std::string("João & Ana"));
    igual("Reabrir: endereco UTF-8",reaberto.registros().clientes.at(0).endereco,std::string("Praça da Sé, 42"));
    igual("Reabrir: salario",reaberto.registros().funcionarios.at(0).salario,Dinheiro(234567));
    igual("Reabrir: quarto ocupado",reaberto.registros().quartos.at(0).ocupado,true);
    igual("Reabrir: diarias",reaberto.registros().estadias.at(0).diarias,2);
    igual("Reabrir: pontos",reaberto.pontos(1),std::int64_t(20));
    igual("Codigo automatico apos reabrir",reaberto.cadastrarCliente("Outro","Rua B","74"),2);
    igual("Baixa apos reabrir 2 vezes 12345",reaberto.baixarEstadia(1),Dinheiro(24690));
    Hotel novamente(p.caminho);
    igual("Reabrir apos baixa: finalizada",novamente.registros().estadias.at(0).finalizada,true);
    igual("Reabrir apos baixa: desocupado",novamente.registros().quartos.at(0).ocupado,false);
    erro("Reabrir e repetir baixa",[&]{novamente.baixarEstadia(1);},"ja finalizada");
    fs::create_directory(p.caminho/"9999999999999999.tmp");
    igual("Transacao temporaria incompleta e ignorada",Hotel(p.caminho).registros().clientes.size(),std::size_t(2));
    auto corromper=[&](const std::string& nome, const std::function<void(const fs::path&)>& modificar) {
        Pasta copia;
        fs::path ultima;
        for (const auto& e:fs::directory_iterator(p.caminho))
            if (e.path().extension()!=".tmp" && (ultima.empty() || e.path()>ultima)) ultima=e.path();
        auto destino=copia.caminho/ultima.filename();
        fs::copy(ultima,destino,fs::copy_options::recursive);
        modificar(destino);
        erro(nome,[&]{Hotel invalido(copia.caminho);});
    };
    corromper("Arquivo clientes ausente",[](const fs::path& v){fs::remove(v/"clientes.dat");});
    corromper("Arquivo clientes vazio",[](const fs::path& v){std::ofstream a(v/"clientes.dat",std::ios::binary|std::ios::trunc);});
    corromper("Arquivo estadias truncado",[](const fs::path& v){fs::resize_file(v/"estadias.dat",15);});
    corromper("Bytes extras no arquivo quartos",[](const fs::path& v){std::ofstream a(v/"quartos.dat",std::ios::binary|std::ios::app); a.put('x');});
    corromper("Tamanho de string malformado",[](const fs::path& v){
        std::fstream a(v/"clientes.dat",std::ios::binary|std::ios::in|std::ios::out);
        a.seekp(16); binario::escrever<std::uint32_t>(a,5000);
    });
    Pasta falha;
    auto bloqueado=falha.caminho/"arquivo";
    Hotel semEscrita(bloqueado);
    {std::ofstream arquivo(bloqueado); arquivo<<"bloqueado";}
    erro("Falha de gravacao por diretorio ocupado por arquivo",[&]{semEscrita.cadastrarCliente("Ana","Rua","73");});
    igual("Falha de gravacao nao altera memoria",semEscrita.registros().clientes.size(),std::size_t(0));
    Pasta invalida;
    auto d=novamente.registros(); d.clientes.push_back(d.clientes.at(0));
    Arquivos(invalida.caminho).salvar(d);
    erro("Arquivo com codigo duplicado rejeitado ao carregar",[&]{Hotel h(invalida.caminho);},"duplicado");
}
