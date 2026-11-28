#include "Chao.h"

using namespace Entidades;

Chao::Chao() :
	Entidade(),
	espessura(80.f)
{
	corpo.setFillColor(sf::Color(90, 60, 40));
}

Chao::~Chao() {}


void Chao::executar() {
	// O chao e estatico; nao precisa atualizar sua posicao.
}

void Chao::ajustarAoMundo(const sf::Vector2f& mundo) {
	corpo.setSize(sf::Vector2f(mundo.x, espessura));
	setPosicao(sf::Vector2f(0.f, mundo.y - espessura));
}
