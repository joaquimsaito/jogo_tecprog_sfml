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

            void executar() override;
            void obstaculizar(Personagens::Jogador* pJ) override;
            void salvar(std::ostream& buffer) override;
            void recuperar(std::istream& buffer) override;
        };
    }
}
