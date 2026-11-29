#pragma once

#include "Fase.h"

namespace Entidades {
    namespace Personagens {
        class Glorp;
    }
}

namespace Fases {
    class FaseSegunda : public Fase {
    private:
        const int maxZlurps;
        const int maxGlorps;
        const int maxProjeteis;

        const int maxEspinhos;
    protected:
        void criarZlurps();
        void criarGlorps();
        void criarProjeteis(Entidades::Personagens::Glorp* pGlorp);
        void criarEspinhos();
        void criarInimigos() override;
        void criarObstaculos() override;

    public:
        FaseSegunda();
        ~FaseSegunda();
    };
}