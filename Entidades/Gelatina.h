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

            const bool bloquear(Personagens::Personagem* pPer) override;
            void executar();
            void obstaculizar(Personagens::Jogador* pJ);
            void salvar(std::ostream& buffer); //
            void recuperar(std::istream& buffer); //
        };
    }
}
