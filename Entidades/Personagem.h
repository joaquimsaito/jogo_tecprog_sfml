#pragma once

#include "Entidade.h"

namespace Entidades {
    namespace Personagens {
        class Personagem : public Entidade {
        public:
            static const float GRAVIDADE; //gravidade unica

        protected:
            int num_vidas;
            sf::Vector2f velocidade;
            sf::Vector2f aceleracao;
            sf::Vector2f velocidadeMaxima;
            bool noChao;
            float fatorAtrito;

            void setAceleracao(const sf::Vector2f& a);
            void setVelocidadeMaxima(const sf::Vector2f& vm);

            void integrar();

            virtual void atualizarFrame() = 0;
        public:
            Personagem();
            Personagem(const int vidas);
            virtual ~Personagem();

            void setVelocidade(const sf::Vector2f& v);
            void setNoChao(const bool c);
            void setFatorAtrito(const float f);

            const int getNumVidas() const;
            const sf::Vector2f getVelocidade() const;
            const sf::Vector2f getVelocidadeMaxima() const;
            const bool getNoChao() const;
            const bool estaVivo() const;

            virtual void executar() = 0;
            virtual void mover() = 0;
        };
    }
}
