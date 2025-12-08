#pragma once
#include "modelos.h"
#include <filesystem>

namespace hotel {
class Arquivos {
    std::filesystem::path pasta;
public:
    explicit Arquivos(std::filesystem::path diretorio);
    Dados ler() const;
    void salvar(const Dados& dados) const;
};
}
