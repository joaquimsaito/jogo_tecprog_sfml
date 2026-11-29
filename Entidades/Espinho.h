#pragma once

#include "Obstaculo.h"

namespace Entidades {
    namespace Obstaculos {
        class Espinho : public Obstaculo {
        private:
            short int danosidade;

        public:
            Espinho(const short int nivelMaldade = 1);
            ~Espinho();

            void executar();
            void obstaculizar(Personagens::Jogador* pJ);
        };
    }
}