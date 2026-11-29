#pragma once

#include "Obstaculo.h"

namespace Entidades {
    namespace Obstaculos {
        class Plataforma : public Obstaculo {
        private:
            int altura;
            bool piscando;
            float tempoPiscando;
            float tempoAusente;
            bool contato;
            bool emCima;

        public:
            Plataforma(); 
            Plataforma(const bool metade);
            ~Plataforma();

            void executar();
            void obstaculizar(Personagens::Jogador* pJ);
        };
    }
}
