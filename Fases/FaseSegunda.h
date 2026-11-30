#pragma once

#include "Fase.h"
#include <iostream> //
#include <map> //
#include <string> //

namespace Entidades {
    namespace Personagens {
        class Glorp;
    }
}

namespace Fases {
    class FaseSegunda : public Fase {
    private:
        const int maxBogs;
        const int maxGlorps;
        const int maxProjeteis;

        const int maxEspinhos;
        std::map<int, Entidades::Personagens::Glorp*> glorps; // id salvo -> Glorp recriado
    protected:
        void criarGlorps();
        void criarProjeteis(Entidades::Personagens::Glorp* pGlorp);
        void criarEspinhos();
        void criarInimigos() override;
        void criarObstaculos() override;
        Entidades::Entidade* criarEntidade(const std::string& tag, std::istream& buffer) override; //

    public:
        FaseSegunda();
        FaseSegunda(const bool recuperar); //
        ~FaseSegunda();
    };
}