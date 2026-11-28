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
	corpo.setSize(sf::Vector2f(largura, 10.f)); //bloco baixo e largo apoiado no chao; nada parecido com a faixa fina da plataforma
	corpo.setFillColor(sf::Color::Cyan);
}

Gelatina::~Gelatina() {}


const bool Gelatina::bloquear(Personagens::Personagem* pPer, const bool habilitaPulo) {
	return false;
}

void Gelatina::executar() {
	//executar eh diferente das demais classes: a gelatina treme (oscila a opacidade)
	tempo += getDt();
	const std::uint8_t alfa = static_cast<std::uint8_t>(190.f + 50.f * std::sin(tempo * 4.f));
	corpo.setFillColor(sf::Color(0, 255, 255, alfa));
}

void Gelatina::obstaculizar(Personagens::Jogador* pJ) {
	//a gelatina nao bloqueia: deixa o jogador mais lento e impede o pulo enquanto ele estiver sobre ela
	if (!pJ) return;
	pJ->setFatorAtrito(0.4f);
	pJ->setNoChao(false);
}
