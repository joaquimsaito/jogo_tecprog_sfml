#pragma once

#include "Entidade.h"

namespace Entidades {
    class Chao : public Entidade {
    private:
        float espessura;

    public:
        Chao();
        ~Chao();

        void executar() override;
        void salvar(std::ostream& buffer) override;
        void recuperar(std::istream& buffer) override;
        void ajustarAoMundo(const sf::Vector2f& mundo);
        void setTextura(const std::string& nome);
    };
}
