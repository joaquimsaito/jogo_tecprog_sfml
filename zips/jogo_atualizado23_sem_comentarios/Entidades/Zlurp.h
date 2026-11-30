#pragma once

#include "Inimigo.h"

namespace Entidades {
    namespace Personagens {
        class Zlurp : public Inimigo {
        private:
            int tamanho;
            float tempoParado;
            float intervaloPulo;

            void atualizarFrame() override;
        public:
            Zlurp();
            Zlurp(const int nivelMaldade);
            ~Zlurp();

            void executar() override;
            void mover() override;
            void danificar(Jogador* pJ) override;
            void salvar(std::ostream& buffer) override;
            void recuperar(std::istream& buffer) override;
        };
    }
}
