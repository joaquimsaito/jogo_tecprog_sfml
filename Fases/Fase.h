#pragma once

#include <SFML/Graphics.hpp>
#include "../Ente.h"
#include "../Listas/ListaEntidades.h"
#include "../Gerenciadores/Gerenciador_Colisoes.h"

namespace Entidades {
    namespace Personagens {
        class Jogador;
        class Inimigo;
    }
    namespace Obstaculos {
        class Obstaculo;
    }
}

namespace Fases {

    class Fase : public Ente {
    protected:
        Listas::ListaEntidades lista_ents;   // dona das entidades do cenario (o Jogador eh do Jogo)
        Gerenciadores::Gerenciador_Colisoes GC;

        // o Jogador ta pertencendo ao Jogo; a Fase so conhece ele (N deleta)
        Entidades::Personagens::Jogador* pJog1;

        const int maxBogs;
        const int maxPlataformas;
        // NOVO: minimo de entidades por classe (3), usado por sortear(); evita static e numero magico.
        const int minEnts;

        // NOVO: tamanho do mundo (janela), lido uma vez do Gerenciador_Grafico, para posicionar o cenario (Req. 8).
        sf::Vector2f tamanhoMundo;
        sf::Vector2f posInicialJogador;
        // NOVO: y do topo do chao; inimigos e gelatinas nascem apoiados nele (Req. 3 "com chao").
        float topoChao;

        // NOVO: Req. 3 - toda fase tem chao; cria, inclui na lista e registra em Gerenciador_Colisoes::setChao.
        void criarChao();
        // NOVO: "posicao onde serao colocados e inclusao na lista de entidades" (inimigos).
        void incluirInimigo(Entidades::Personagens::Inimigo* pInim);
        // NOVO: "posicao onde serao colocados e inclusao na lista de entidades" (obstaculos).
        void incluirObstaculo(Entidades::Obstaculos::Obstaculo* pObs, const sf::Vector2f& pos);

        void criarInimFaceis();
        void criarPlataformas();
        void criarCenario(); // chao + obstaculos + inimigos

        virtual void criarInimigos() = 0;
        virtual void criarObstaculos() = 0;

    public:
        Fase();
        virtual ~Fase();

        int sortear(const int maxEnts); //apenas o maximo, pois o minimo de entidades eh 3 pra cada classe

        // executa as entidades, resolve colisoes e desenha
        void executar();

        void setJogador(Entidades::Personagens::Jogador* pJ);
    };
}
