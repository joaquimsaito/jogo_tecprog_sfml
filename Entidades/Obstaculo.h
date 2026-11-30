#pragma once

#include "Entidade.h"

namespace Entidades {
    namespace Personagens {
        class Jogador;
        class Personagem;
    }

    namespace Obstaculos {
        class Obstaculo : public Entidade {
        protected:
            bool danoso;
            bool ativo;

            void salvarDataBuffer(std::ostream& buffer) const; //
            void recuperarDataBuffer(std::istream& buffer); //

        public:
            Obstaculo();
            Obstaculo(const bool pDanoso);
            virtual ~Obstaculo();

            const bool getDanoso() const;
            const bool getAtivo() const;

            virtual const bool bloquear(Personagens::Personagem* pPer);

            virtual void executar() = 0;

            virtual void obstaculizar(Personagens::Jogador* pJ) = 0;
            virtual void salvar(std::ostream& buffer) = 0; //
            virtual void recuperar(std::istream& buffer) = 0; //
        };
    }
}
