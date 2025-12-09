#include "hotel.h"

namespace hotel {
std::int64_t Hotel::pontos(int cliente) const {
    std::int64_t total=0;
    for (const auto& e:estadiasCliente(cliente)) total+=static_cast<std::int64_t>(e.diarias)*10;
    return total;
}
}
