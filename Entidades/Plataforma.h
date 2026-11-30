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

            void executar();
            void obstaculizar(Personagens::Jogador* pJ);
            void salvar(std::ostream& buffer); //
            void recuperar(std::istream& buffer); //
        };
    }
}
