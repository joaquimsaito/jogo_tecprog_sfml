#include "Chao.h"
#include "../Gerenciadores/Gerenciador_Grafico.h"

using namespace Entidades;
using namespace Gerenciadores;

Chao::Chao() :
	Entidade(),
	espessura(72.f)
{
	corpo.setFillColor(sf::Color(90, 60, 40));
}

Chao::~Chao() {}


void Chao::executar() {
	// O chao e estatico; nao precisa atualizar sua posicao.
}

void Chao::ajustarAoMundo(const sf::Vector2f& mundo) {
	espessura = mundo.x * 164.f / 1920.f;//o chao desenhado no cenario ocupa ~14% da altura (topo em ~86%)
	corpo.setSize(sf::Vector2f(mundo.x, espessura));
	setPosicao(sf::Vector2f(0.f, mundo.y - espessura));
}

void Chao::setTextura(const std::string& nome) {
	if (!pGG) return;
	const sf::Texture* pTex = pGG->getTextura(nome);
	if (!pTex) return; //sem imagem: fica o retangulo marrom
	corpo.setTexture(pTex, true);
	corpo.setTextureRect(sf::IntRect(sf::Vector2i(0, 28), sf::Vector2i(1920, 164)));
	corpo.setFillColor(sf::Color::White);
}