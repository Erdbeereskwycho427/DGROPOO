#pragma once
#include <glm/glm.hpp>

namespace Mapa {
    const glm::vec2 Casa(0,25);
    const glm::vec2 Cueva(-100,165);
    constexpr float EscalaCueva=1.6f;
    constexpr float HundimientoCueva=.7f;
    inline glm::vec2 PosicionKnuckles() { return Cueva+glm::vec2(-EscalaCueva,0); }
    inline glm::vec2 InicioZombi(int indice) { return indice%2==0?glm::vec2(-18,-36):glm::vec2(25,-35); }
}
