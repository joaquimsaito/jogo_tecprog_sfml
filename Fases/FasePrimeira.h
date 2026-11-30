#pragma once

#include "Fase.h"
#include <iostream> //
#include <string> //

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
        Entidades::Entidade* criarEntidade(const std::string& tag, std::istream& buffer) override; //

    public:
        FasePrimeira();
        FasePrimeira(const bool recuperar); //
        ~FasePrimeira();
    };
}
