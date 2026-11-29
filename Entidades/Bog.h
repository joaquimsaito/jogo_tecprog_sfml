#pragma once

#include "Inimigo.h"

namespace Entidades {
    namespace Personagens {
        class Bog : public Inimigo {
        private:
            const float velocidadeBase;
            const float passo;

            void atualizarFrame();
        public:
            Bog(const int nivelMaldade = 1);
            ~Bog();

            void executar();
            void mover();
            void danificar(Jogador* pJ);
        };
    }
}
