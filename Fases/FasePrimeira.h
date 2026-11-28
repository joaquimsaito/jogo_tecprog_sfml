#pragma once

#include "Fase.h"

namespace Fases {

    class FasePrimeira : public Fase {
    private:
        const int maxZlurps;
        const int maxGelatinas;

    protected:
        void criarInimMedios();
        void criarObstMedios();
        void criarInimigos() override;
        void criarObstaculos() override;

    public:
        FasePrimeira();
        ~FasePrimeira();
    };
}
