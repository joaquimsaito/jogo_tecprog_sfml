#pragma once

#include "Obstaculo.h"

namespace Entidades {
    namespace Obstaculos {
        class Espinho : public Obstaculo {
        private:
            short int danosidade;
            bool contato;
        public:
            Espinho();
            Espinho(const short int nivelDanosidade);
            ~Espinho();

            void executar();
            void obstaculizar(Personagens::Jogador* pJ);
        };
    }
}