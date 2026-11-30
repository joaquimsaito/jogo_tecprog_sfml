#pragma once

#include "Fase.h"

namespace Fases {

    class FasePrimeira : public Fase {
    private:
        const int maxBogs; //
        const int maxZlurps;
        const int maxGelatinas;

    protected:
        void criarZlurps();
        void criarGelatinas();
        void criarInimigos() override;
        void criarObstaculos() override;

    public:
        FasePrimeira();
        ~FasePrimeira();
    };
}
