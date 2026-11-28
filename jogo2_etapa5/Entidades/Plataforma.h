#pragma once

#include "Obstaculo.h"

namespace Entidades {
    namespace Obstaculos {
        class Plataforma : public Obstaculo {
        private:
            //...atributos de plataforma que permitem a mecanica de obstacularizar
            int altura;
            // NOVO: fases do ciclo "piscar, desaparecer e reaparecer" (comentarios de executar/obstaculizar).
            enum Estado { ESTAVEL, PISCANDO, AUSENTE };
            // NOVO: estado atual do ciclo de piscar/desaparecer.
            Estado estado;
            // NOVO: tempo acumulado (dt) no estado atual.
            float tempoEstado;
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
