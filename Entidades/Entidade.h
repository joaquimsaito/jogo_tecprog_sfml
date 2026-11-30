#pragma once

#include <SFML/Graphics.hpp>
#include "../Ente.h"
#include "../Salvavel.h" //
#include<string>

namespace Entidades {
    class Entidade : public Ente, public Salvavel { //
    protected:
        sf::RectangleShape corpo;
        sf::Vector2f posicao;

        void setFrame(const std::string& nome);
        void salvarDataBuffer(std::ostream& buffer) const; //
        void recuperarDataBuffer(std::istream& buffer); //
    public:
        Entidade();
        virtual ~Entidade();

        void setPosicao(const sf::Vector2f& p);

        const sf::Vector2f getPosicao() const;
        const sf::Vector2f getTamanho() const;
        float getCentroX() const; //

        virtual void executar() = 0;
        virtual void salvar(std::ostream& buffer) = 0; //
        virtual void recuperar(std::istream& buffer) = 0; //
    };
}
