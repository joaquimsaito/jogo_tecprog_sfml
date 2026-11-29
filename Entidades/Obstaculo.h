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

        public:
            Obstaculo();
            Obstaculo(const bool pDanoso);
            virtual ~Obstaculo();

            const bool getDanoso() const;
            const bool getAtivo() const;

            virtual const bool bloquear(Personagens::Personagem* pPer, const bool habilitaPulo = true);

            virtual void executar() = 0;

            virtual void obstaculizar(Personagens::Jogador* pJ) = 0;
        };
    }
}
