#pragma once

#include "Entidade.h"

namespace Entidades {
    class Chao : public Entidade {
    private:
        float espessura;

    public:
        Chao();
        ~Chao();

        void executar();
        void ajustarAoMundo(const sf::Vector2f& mundo);
        void setTextura(const std::string& nome);
    };
}
