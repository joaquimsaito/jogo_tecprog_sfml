#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <iostream> //
#include "../Ente.h"
#include "../Salvavel.h" //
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
    class Entidade; //
    class Chao;
    class Projetil;
}

namespace Fases {

    class Fase : public Ente, public Salvavel { //
    protected:
        Listas::ListaEntidades lista_ents;
        Gerenciadores::Gerenciador_Colisoes GC;
        std::vector<Entidades::Personagens::Jogador*> jogadores;

        const int maxPlataformas;
        const int minEnts;

        sf::Vector2f tamanhoMundo;
        Entidades::Chao* pChao;
        bool concluida;
        bool derrota;
        bool confirmada;
        bool pausada;
        bool sairParaMenu;
        bool salva; //
        float atraso;
        std::string nomeCenario; //
        std::string nomeChao; //

        int sortear(const int maxEnts); //
        void criarChao();
        void incluirInimigo(Entidades::Personagens::Inimigo* pInim);
        void incluirObstaculo(Entidades::Obstaculos::Obstaculo* pObs, const sf::Vector2f& pos);
        void incluirNaFaixa(Entidades::Obstaculos::Obstaculo* pObs, const int i, const int quantidade); //
        void incluirProjetil(Entidades::Projetil* pProj);

        void criarBogs(const int maximo, const int nivelMinimo); //
        void criarPlataformas();
        void criarCenario(const bool recuperar); //

        void atualizar(); //
        void desenharFase(); //
        void desenharHUD();
        void desenharAviso(); //

        virtual void criarInimigos() = 0;
        virtual void criarObstaculos() = 0;
        virtual Entidades::Entidade* criarEntidade(const std::string& tag, std::istream& buffer); // fabrica (recuperacao)

    public:
        Fase();
        Fase(const std::string& cenario, const std::string& chao);
        virtual ~Fase();

        virtual void executar();
        void salvar(std::ostream& buffer); //
        void recuperar(std::istream& buffer); //

        void incluirJogador(Entidades::Personagens::Jogador* pJ);

        const bool getConfirmada() const;
        const bool getSairParaMenu() const;
    };
}
