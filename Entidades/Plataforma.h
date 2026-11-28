#pragma once

#include "Obstaculo.h"

namespace Entidades {
    namespace Obstaculos {
        class Plataforma : public Obstaculo {
        private:
            //...atributos de plataforma que permitem a mecanica de obstacularizar
            int altura;
            // NOVO: ciclo "piscar, desaparecer e reaparecer" (comentarios de executar/obstaculizar); sem enum: so um indicador e dois cronometros.
            bool piscando;
            // NOVO: tempo (dt) desde que comecou a piscar.
            float tempoPiscando;
            // NOVO: tempo (dt) desde que sumiu (ativo == false); ao passar de 3 s a plataforma reaparece.
            float tempoAusente;
            // NOVO: o jogador tocou na plataforma neste quadro (marcado em obstaculizar, consumido em executar).
            bool contato;
            // NOVO: o jogador ja estava em cima no quadro anterior (sorteia o piscar so ao pisar, nao a cada quadro).
            bool emCima;

        public:
            // NOVO: parametro sorteado pela Fase ("30% de chance de nascer com metade de seu tamanho").
            Plataforma(const bool metade = false);
            ~Plataforma();

            void executar();
            void obstaculizar(Personagens::Jogador* pJ);
        };
    }
}
