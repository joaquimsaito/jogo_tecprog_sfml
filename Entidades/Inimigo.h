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

            void salvarDataBuffer(std::ostream& buffer) const; //
            void recuperarDataBuffer(std::istream& buffer); //

        public:
            Inimigo();
            Inimigo(const int nivelMaldade, const int vidas);
            virtual ~Inimigo();

            const bool getNeutralizado() const;

            void inverterDirecao();
            const bool neutralizar();

            virtual void executar() = 0;
            virtual void mover() = 0;
            virtual void danificar(Jogador* pJ) = 0;
            virtual void salvar(std::ostream& buffer) = 0; //
            virtual void recuperar(std::istream& buffer) = 0; //
        };
    }
}
