#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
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
    class Chao;
    class Projetil;
}

namespace Fases {

    class Fase : public Ente {
    protected:
        Listas::ListaEntidades lista_ents;
        Gerenciadores::Gerenciador_Colisoes GC;
        std::vector<Entidades::Personagens::Jogador*> jogadores;

        const int maxBogs;
        const int maxPlataformas;
        const int minEnts;

        sf::Vector2f tamanhoMundo;
        sf::Vector2f posInicialJogador;
        Entidades::Chao* pChao;
        bool concluida;
        bool derrota;
        bool confirmada;
        bool pausada; //
        bool sairParaMenu; //
        float atraso;

        sf::Vector2f posicaoInicial(const std::size_t indice) const;
        void criarChao();
        void incluirInimigo(Entidades::Personagens::Inimigo* pInim);
        void incluirObstaculo(Entidades::Obstaculos::Obstaculo* pObs, const sf::Vector2f& pos);
        void incluirProjetil(Entidades::Projetil* pProj);

        void criarBogs();
        void criarPlataformas();
        void criarCenario();
        void desenharHUD();
        void desenharResultado();

        virtual void criarInimigos() = 0;
        virtual void criarObstaculos() = 0;

        std::string nomeCenario;
        std::string nomeChao;
    public:
        Fase();
        Fase(const std::string& cenario, const std::string& chao);
        virtual ~Fase();

        int sortear(const int maxEnts);

        virtual void executar();

        void incluirJogador(Entidades::Personagens::Jogador* pJ);

        const bool getConfirmada() const;
        const bool getSairParaMenu() const; //
    };
}
