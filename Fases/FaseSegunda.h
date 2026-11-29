#pragma once

#include "Fase.h"

namespace Fases {
    class FaseSegunda : public Fase {
    private:
        const int maxZlurps;
        //const int maxChefoes;

        const int maxEspinhos;
    protected:
        void criarZlurps();
        void criarEspinhos();
        //void criarGlorps();
        void criarInimigos() override;
        void criarObstaculos() override;

    public:
        FaseSegunda();
        ~FaseSegunda();
    };
}