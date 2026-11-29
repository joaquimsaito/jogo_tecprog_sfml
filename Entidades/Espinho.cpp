#include "Espinho.h"
#include "Jogador.h"

using namespace Entidades::Obstaculos;

Espinho::Espinho() :
	Obstaculo(true),
	danosidade((short int) rand() % 5 + 1)
{
	corpo.setSize(sf::Vector2f(68.f, 36.f));
	setFrame("espinhos");
}

Espinho::~Espinho() {}


void Espinho::executar() {
}

void Espinho::obstaculizar(Personagens::Jogador* pJ) {
	if (!pJ) return;
	const float centroJogador = pJ->getPosicao().x + pJ->getTamanho().x / 2.f;
	const float centroEspinho = posicao.x + getTamanho().x / 2.f;
	float empurrao = 100.f * danosidade;
	if (centroJogador < centroEspinho) empurrao = -empurrao;
	pJ->sofrerDano(1, empurrao);
}