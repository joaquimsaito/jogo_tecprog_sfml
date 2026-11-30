#pragma once

#include "Personagem.h"

namespace Entidades {
    namespace Personagens {
        class Jogador;

        class Inimigo : public Personagem {
        protected:
            int nivel_maldade;
            bool direcao;
            bool neutralizado;

        public:
            Inimigo();
            Inimigo(const int nivelMaldade, const int vidas);
            virtual ~Inimigo();

            void setDirecao(const bool d);

            const int getNivelMaldade() const;
            const bool getNeutralizado() const;

            void inverterDirecao();
            const bool neutralizar();

            virtual void executar() = 0;
            virtual void mover() = 0;
            virtual void danificar(Jogador* pJ) = 0;
        };
    }
}   
