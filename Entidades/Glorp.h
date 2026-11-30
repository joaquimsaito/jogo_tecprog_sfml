#pragma once

#include "Inimigo.h"
#include <vector>

namespace Entidades {
    class Projetil;

    namespace Personagens {
        class Glorp : public Inimigo {
        private:
            short int forca; //
            float tempo;
            bool carregando;
            std::vector<Projetil*> projeteis;
            const std::vector<Jogador*>* pJogadores;

            Jogador* jogadorProximo() const;
            Projetil* projetilLivre() const;
            void disparar();
            void atualizarFrame();
        public:
            Glorp();
            Glorp(const int nivelMaldade);
            ~Glorp();

            void setJogadores(const std::vector<Jogador*>* pJ);
            void incluirProjetil(Projetil* pProj);

            const short int getForca() const; //

            void executar();
            void mover();
            void danificar(Jogador* pJ);
            void salvar(std::ostream& buffer); //
            void recuperar(std::istream& buffer); //
        };
    }
}