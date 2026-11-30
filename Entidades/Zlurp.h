#pragma once

#include "Inimigo.h"

namespace Entidades {
    namespace Personagens {
        class Zlurp : public Inimigo {
        private:
            int tamanho;
            float tempoParado;
            float intervaloPulo;

            void atualizarFrame();
        public:
            Zlurp();
            Zlurp(const int nivelMaldade);
            ~Zlurp();

            void executar();
            void mover();
            void danificar(Jogador* pJ);
        };
    }
}
