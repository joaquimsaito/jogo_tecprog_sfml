#pragma once

#include "Obstaculo.h"

namespace Entidades {
    namespace Obstaculos {
        class Espinho : public Obstaculo {
        private:
            const short int danosidade;
        public:
            Espinho();
            ~Espinho();

            void executar();
            void obstaculizar(Personagens::Jogador* pJ);
        };
    }
}