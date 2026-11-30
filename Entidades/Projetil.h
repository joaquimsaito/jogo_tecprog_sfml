#pragma once

#include "Entidade.h"

namespace Entidades {
    namespace Personagens {
        class Glorp;
    }

    class Projetil : public Entidade {
    private:
        Personagens::Glorp* pChefao;
        sf::Vector2f velocidade;
        float gravidade;
        bool ativo;

    public:
        Projetil();
        Projetil(const float grav);
        ~Projetil();

        void setChefao(Personagens::Glorp* pC);

        const int getDano() const;
        const bool getAtivo() const;

        void lancar(const sf::Vector2f& pos, const sf::Vector2f& vel);
        void desativar();

        void executar() override;
        void salvar(std::ostream& buffer) override;
        void recuperar(std::istream& buffer) override;
    };
}
