#include "Espinho.h"
#include "Jogador.h"

using namespace Entidades::Obstaculos;

Espinho::Espinho() : Espinho(1) {}

Espinho::Espinho(const short int nivelMaldade) :
	Obstaculo(true),
	danosidade(nivelMaldade)
{
	corpo.setSize(sf::Vector2f(68.f, 36.f));
	setFrame("espinhos");
}

Espinho::~Espinho() {}


void Espinho::executar() {
}

void Espinho::obstaculizar(Personagens::Jogador* pJ) {
	if (!pJ || !ativo) return;
	bloquear(pJ);

	if (!danoso) return;
	const float centroJogador = pJ->getPosicao().x + pJ->getTamanho().x / 2.f;
	const float centroEspinho = posicao.x + getTamanho().x / 2.f;
	float empurrao = 100.f + 40.f * danosidade;
	if (centroJogador < centroEspinho) empurrao = -empurrao;
	pJ->sofrerDano(1, empurrao);
}