#include "Gelatina.h"
#include "Jogador.h"

#include <cmath>
#include <cstdint>

using namespace Entidades::Obstaculos;

Gelatina::Gelatina(const float larg) :
	Obstaculo(false),
	largura(larg),
	tempo(0.f)
{
	corpo.setSize(sf::Vector2f(largura, 60.f)); //bloco baixo e largo apoiado no chao; nada parecido com a faixa fina da plataforma
	corpo.setFillColor(sf::Color::Cyan);
}

Gelatina::~Gelatina() {}


void Gelatina::executar() {
	//executar eh diferente das demais classes: a gelatina treme (oscila a opacidade)
	tempo += getDt();
	const std::uint8_t alfa = static_cast<std::uint8_t>(190.f + 50.f * std::sin(tempo * 4.f));
	corpo.setFillColor(sf::Color(0, 255, 255, alfa));
}

void Gelatina::obstaculizar(Personagens::Jogador* pJ) {
	//a gelatina deve impedir que o jogador atravesse ela
	//ela deve possuir um atrito que diminui a velocidade do jogador,
	//impedindo que ele pule quando estiver em cima dele
	if (!pJ) return;
	bloquear(pJ, false); //false: em cima da gelatina o jogador nao ganha noChao, entao nao pula
	pJ->setFatorAtrito(0.4f);
}
