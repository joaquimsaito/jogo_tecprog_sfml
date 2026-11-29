#include "Espinho.h"
#include "Jogador.h"

using namespace Entidades::Obstaculos;

Espinho::Espinho(const short int nivelMaldade) :
	Obstaculo(true), //danoso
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
	float empurrao = 100.f + 40.f * danosidade; //maldade 1 a 5: 140 a 300 (300 = velocidade maxima do jogador)
	if (centroJogador < centroEspinho) empurrao = -empurrao;
	pJ->sofrerDano(1, empurrao); //invulneravel (1,5 s) ignora o dano repetido
}