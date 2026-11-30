#pragma once

#include "Obstaculo.h"

namespace Entidades {
    namespace Obstaculos {
        class Espinho : public Obstaculo {
        private:
            short int danosidade;
            bool contato;

            void salvarDataBuffer(std::ostream& buffer) const;
            void recuperarDataBuffer(std::istream& buffer);
        public:
            Espinho();
            Espinho(const short int nivelDanosidade);
            ~Espinho();

            void executar() override;
            void obstaculizar(Personagens::Jogador* pJ) override;
            void salvar(std::ostream& buffer) override;
            void recuperar(std::istream& buffer) override;
        };
    }
}
