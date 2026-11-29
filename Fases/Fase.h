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
        Listas::ListaEntidades lista_ents;
        Gerenciadores::Gerenciador_Colisoes GC;
        Entidades::Personagens::Jogador* pJog1;

        const int maxBogs;
        const int maxPlataformas;
        const int minEnts;

        sf::Vector2f tamanhoMundo;
        sf::Vector2f posInicialJogador;
        float topoChao;

        void criarChao();
        void incluirInimigo(Entidades::Personagens::Inimigo* pInim);
        void incluirObstaculo(Entidades::Obstaculos::Obstaculo* pObs, const sf::Vector2f& pos);

        void criarInimFaceis();
        void criarPlataformas();
        void criarCenario(); // chao + obstaculos + inimigos

        virtual void criarInimigos() = 0;
        virtual void criarObstaculos() = 0;

        std::string nomeCenario;
        std::string nomeChao;
    public:
        Fase(const std::string& cenario = "", const std::string& chao = "");
        virtual ~Fase();

        int sortear(const int maxEnts); //apenas o maximo, pois o minimo de entidades eh 3 pra cada classe

        // executa as entidades, resolve colisoes e desenha
        void executar();

        void setJogador(Entidades::Personagens::Jogador* pJ);
    };
}
