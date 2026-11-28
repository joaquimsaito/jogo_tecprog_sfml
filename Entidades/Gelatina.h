#pragma once

#include "Obstaculo.h"

namespace Entidades {
    namespace Obstaculos {
        class Gelatina : public Obstaculo {
        private:
            //atributos de gelatina que permitem a mecanica de obstacularizar
            float largura;
            // NOVO: fase da oscilacao visual; faz o executar() da Gelatina ser diferente do das demais classes.
            float tempo;

        public:
            // NOVO: largura sorteada pela Fase.
            Gelatina(const float larg = 120.f);
            ~Gelatina();

            virtual const bool bloquear(Personagens::Personagem* pPer, const bool habilitaPulo = true) override;
            void executar();
            void obstaculizar(Personagens::Jogador* pJ);
        };
    }
}
