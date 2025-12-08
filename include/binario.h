#pragma once
#include "validacoes.h"
#include <fstream>
#include <limits>
#include <type_traits>

namespace hotel::binario {
template<class T> void escrever(std::ostream& arq, const T& valor) {
    static_assert(std::is_integral<T>::value, "Somente inteiros");
    // Formato little-endian explicito, independente do layout de structs.
    using U = typename std::make_unsigned<T>::type;
    U n = static_cast<U>(valor);
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        char c = static_cast<char>((n >> (i*8)) & 255);
        arq.write(&c, 1);
    }
    exigir(bool(arq), "Falha ao gravar arquivo binario.");
}
template<class T> T ler(std::istream& arq) {
    static_assert(std::is_integral<T>::value, "Somente inteiros");
    using U = typename std::make_unsigned<T>::type;
    U n = 0;
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        unsigned char c{};
        arq.read(reinterpret_cast<char*>(&c), 1);
        exigir(bool(arq), "Arquivo binario truncado.");
        n |= static_cast<U>(c) << (i*8);
    }
    exigir(n <= static_cast<U>(std::numeric_limits<T>::max()), "Inteiro fora do intervalo no arquivo.");
    return static_cast<T>(n);
}
inline void escrever(std::ostream& a, const std::string& s) {
    exigir(s.size() <= 4096, "Texto muito longo.");
    escrever<std::uint32_t>(a, static_cast<std::uint32_t>(s.size()));
    a.write(s.data(), static_cast<std::streamsize>(s.size()));
    exigir(bool(a), "Falha ao gravar texto.");
}
inline std::string texto(std::istream& a) {
    auto n = ler<std::uint32_t>(a);
    exigir(n <= 4096, "Tamanho de texto corrompido.");
    std::string s(n, '\0');
    a.read(s.data(), n);
    exigir(bool(a), "Texto truncado.");
    return s;
}
}
