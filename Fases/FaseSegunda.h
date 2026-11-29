#pragma once

#include "Fase.h"

namespace Fases {
    class FaseSegunda : public Fase {
    private:
        const int maxBogs;
        //const int maxChefoes;
        const int maxEspinhos;
    protected:
        void criarBogs();
        void criarEspinhos();
        //void criarGlorps();
        void criarInimigos() override;
        void criarObstaculos() override;

    public:
        FaseSegunda();
        ~FaseSegunda();
    };
}