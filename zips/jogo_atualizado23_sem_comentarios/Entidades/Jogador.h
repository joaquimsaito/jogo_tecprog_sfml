#pragma once

#include "Personagem.h"

namespace Entidades {
    class Projetil;
    namespace Personagens {
        class Inimigo;

        class Jogador : public Personagem {
        private:
            float invulneravel;
            int pontos;
            float impulsoX;
            bool segundo;
            std::string prefixo;
            std::string nome;

            void processarEntrada();

            void atualizarFrame() override;
        public:
            Jogador();
            Jogador(const bool seg);
            ~Jogador();

            const int getPontos() const;
            const std::string getNome() const;
            void setNome(const std::string& n);

            void executar() override;
            void mover() override;

            void colidir(Inimigo* pIn);
            void colidir(Projetil* pProj);
            void sofrerDano(const int dano = 1, const float empurrao = 0.f);

            void reiniciar(const sf::Vector2f& pos);
            void salvar(std::ostream& buffer) override;
            void recuperar(std::istream& buffer) override;
            void operator++() { pontos++; };
            void operator--() { pontos--; };
        };
    }
}
