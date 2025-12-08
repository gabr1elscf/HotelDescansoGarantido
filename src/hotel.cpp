#include "hotel.h"
#include "integridade.h"

namespace hotel {
Hotel::Hotel(const std::filesystem::path& p):arquivos(p),dados(arquivos.ler()) { validarIntegridade(dados); }
void Hotel::confirmar(Dados novos) {
    validarIntegridade(novos);
    arquivos.salvar(novos);
    dados=std::move(novos); // Memoria muda somente apos persistencia bem-sucedida.
}
}
