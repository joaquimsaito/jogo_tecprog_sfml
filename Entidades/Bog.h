#pragma once

#include "Inimigo.h"

namespace Entidades {
    namespace Personagens {
        class Bog : public Inimigo {
        private:
            const float velocidadeBase;
            const float passo;

            void atualizarFrame() override;
        public:
            Bog();
            Bog(const int nivelMaldade);
            ~Bog();

            void executar() override;
            void mover() override;
            void danificar(Jogador* pJ) override;
            void salvar(std::ostream& buffer) override;
            void recuperar(std::istream& buffer) override;
        };
    }
}
