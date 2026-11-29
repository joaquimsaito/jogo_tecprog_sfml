#pragma once

#include "Fase.h"

namespace Fases {
    class FaseSegunda : public Fase {
    private:
        const int maxZlurps;
        //const int maxChefoes;
    protected:
        void criarInimMedios();
        //void criarGlorps();
        void criarInimigos() override;
        void criarObstaculos() override;

    public:
        FaseSegunda();
        ~FaseSegunda();
    };
}