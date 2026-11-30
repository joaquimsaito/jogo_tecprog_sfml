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
            Bog();
            Bog(const int nivelMaldade);
            ~Bog();

            void executar();
            void mover();
            void danificar(Jogador* pJ);
            void salvar(std::ostream& buffer); //
            void recuperar(std::istream& buffer); //
        };
    }
}
