#pragma once

#include <list>
#include <set>
#include <vector>
#include <SFML/System/Vector2.hpp>

namespace Entidades {
    class Entidade;
    class Chao;
    class Projetil;
    namespace Personagens {
        class Personagem;
        class Jogador;
        class Inimigo;
    }
    namespace Obstaculos {
        class Obstaculo;
    }
}

namespace Gerenciadores {

    class Gerenciador_Colisoes {
    private:
        std::vector<Entidades::Personagens::Inimigo*> LIs;
        std::list<Entidades::Obstaculos::Obstaculo*> LOs;
        std::set<Entidades::Projetil*> LPs;
        const std::vector<Entidades::Personagens::Jogador*>* pJogadores; //

        Entidades::Chao* pChao;
        const sf::Vector2f* limitesMundo;

        const bool verificarColisao(const Entidades::Entidade* pE1, const Entidades::Entidade* pE2) const;
        void pousarNoChao(Entidades::Personagens::Personagem* pPer);
        const bool limitarAoMundo(Entidades::Personagens::Personagem* pPer); //

        void tratarColisoesJogsObstacs(Entidades::Personagens::Jogador* pJog);
        void tratarColisoesJogsInimgs(Entidades::Personagens::Jogador* pJog);
        void tratarColisoesJogsProjeteis(Entidades::Personagens::Jogador* pJog);
        void tratarColisoesInimgsObstacs(Entidades::Personagens::Inimigo* pInim); //
        void tratarProjeteis();

    public:
        Gerenciador_Colisoes();
        ~Gerenciador_Colisoes();

        void setJogadores(const std::vector<Entidades::Personagens::Jogador*>* pJ); //
        void setChao(Entidades::Chao* pC);
        void setLimitesMundo(const sf::Vector2f* limites);

        void incluirInimigo(Entidades::Personagens::Inimigo* pi);
        void incluirObstaculo(Entidades::Obstaculos::Obstaculo* po);
        void incluirProjetil(Entidades::Projetil* pp);

        const bool todosNeutralizados() const;
        Entidades::Personagens::Inimigo* retirarInimigoCaido();

        void executar();
    };
}