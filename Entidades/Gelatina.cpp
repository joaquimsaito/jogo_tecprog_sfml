#include "Gelatina.h"
#include "Jogador.h"

#include <cmath>
#include <cstdint>

using namespace Entidades::Obstaculos;

Gelatina::Gelatina() : Gelatina(120.f) {}

Gelatina::Gelatina(const float larg) :
	Obstaculo(false),
	largura(larg),
	tempo(0.f)
{
	corpo.setSize(sf::Vector2f(largura * 0.9f, largura * 0.9f * 44.f / 264.f));
	setFrame("gelatina");
}

Gelatina::~Gelatina() {}


const bool Gelatina::bloquear(Personagens::Personagem* pPer) {
	return false;
}

void Gelatina::executar() {
	tempo += getDt();
	const std::uint8_t alfa = static_cast<std::uint8_t>(190.f + 50.f * std::sin(tempo * 4.f));
	corpo.setFillColor(sf::Color(255, 255, 255, alfa));
}

void Gelatina::obstaculizar(Personagens::Jogador* pJ) {
	if (!pJ) return;
	pJ->setFatorAtrito(0.4f);
	pJ->setNoChao(false);
}

void Gelatina::salvar(std::ostream& buffer) { //
	buffer << "gelatina "; //
	salvarDataBuffer(buffer); //
	buffer << largura << " " << tempo << "\n"; //
} //

void Gelatina::recuperar(std::istream& buffer) { //
	recuperarDataBuffer(buffer); //
	buffer >> largura >> tempo; //
} //
