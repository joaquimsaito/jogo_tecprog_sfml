#pragma once

#include "Obstaculo.h"

namespace Entidades {
    namespace Obstaculos {
        class Plataforma : public Obstaculo {
        private:
            int altura;
            bool piscando;
            float tempo;
            bool contato;
            bool emCima;
        public:
            Plataforma();
            Plataforma(const bool metade);
            ~Plataforma();

            void executar() override;
            void obstaculizar(Personagens::Jogador* pJ) override;
            void salvar(std::ostream& buffer) override;
            void recuperar(std::istream& buffer) override;
        };
    }
}
