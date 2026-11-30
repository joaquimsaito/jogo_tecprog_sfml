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
        void salvar(std::ostream& buffer); //
        void recuperar(std::istream& buffer); //
        void ajustarAoMundo(const sf::Vector2f& mundo);
        void setTextura(const std::string& nome);
    };
}
