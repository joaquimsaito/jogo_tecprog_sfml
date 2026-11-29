#pragma once

#include "Obstaculo.h"

namespace Entidades {
    namespace Obstaculos {
        class Gelatina : public Obstaculo {
        private:
            float largura;
            float tempo;

        public:
            Gelatina();
            Gelatina(const float larg);
            ~Gelatina();

            virtual const bool bloquear(Personagens::Personagem* pPer, const bool habilitaPulo = true) override;
            void executar();
            void obstaculizar(Personagens::Jogador* pJ);
        };
    }
}
