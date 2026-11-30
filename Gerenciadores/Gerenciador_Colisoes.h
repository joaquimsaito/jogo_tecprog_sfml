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

    struct DadosColisao {
        bool houveColisao;
        float sobreposicaoX;
        float sobreposicaoY;

        DadosColisao() :
            houveColisao(false),
            sobreposicaoX(0.f),
            sobreposicaoY(0.f) {
        }
    };

    class Gerenciador_Colisoes {
    private:
        std::vector<Entidades::Personagens::Inimigo*> LIs;
        std::list<Entidades::Obstaculos::Obstaculo*> LOs;
        std::vector<Entidades::Personagens::Jogador*> LJs;
        std::set<Entidades::Projetil*> LPs;

        Entidades::Chao* pChao;

        const sf::Vector2f* limitesMundo;

        DadosColisao calcularColisaoAABB(
            const Entidades::Entidade* pE1,
            const Entidades::Entidade* pE2
        ) const;

        void pousarNoChao(Entidades::Personagens::Personagem* pPer);

        void tratarColisoesJogsObstacs(Entidades::Personagens::Jogador* pJog);
        void tratarColisoesJogsInimgs(Entidades::Personagens::Jogador* pJog);
        void tratarColisoesJogsProjeteis(Entidades::Personagens::Jogador* pJog);
        void tratarColisoesInimgsObstacs();
        void tratarProjeteis();
        void tratarLimitesDoMundo();

    public:
        Gerenciador_Colisoes();
        ~Gerenciador_Colisoes();

        void incluirJogador(Entidades::Personagens::Jogador* pJ);
        void setChao(Entidades::Chao* pC);
        void setLimitesMundo(const sf::Vector2f* limites);

        void incluirInimigo(Entidades::Personagens::Inimigo* pi);
        void incluirObstaculo(Entidades::Obstaculos::Obstaculo* po);
        void incluirProjetil(Entidades::Projetil* pp);

        const bool todosNeutralizados() const;
        Entidades::Personagens::Inimigo* retirarInimigoCaido(); //

        void executar();
    };
}
