#include "Bog.h"
#include "Jogador.h"

using namespace Entidades::Personagens;

Bog::Bog(const int nivelMaldade) :
	Inimigo(nivelMaldade, 4),
	velocidadeBase(100.f),
	passo(15.f)
{
	corpo.setSize(sf::Vector2f(30.f, 50.f));
	corpo.setFillColor(sf::Color::Red);
	//velocidade = base (100) + nivelMaldade * passo (15): o nivel de maldade varia a velocidade do inimigo
	setVelocidadeMaxima(sf::Vector2f(velocidadeBase + nivelMaldade * passo, 900.f));
}

Bog::~Bog() {}


void Bog::executar() {
	if (neutralizado) integrar(); //neutralizado: so cai (decisao 5)
	else mover();
}

void Bog::mover() {
	velocidade.x = 0.f;

	if (noChao) {
		if (direcao) velocidade.x = velocidadeMaxima.x;
		else velocidade.x = -velocidadeMaxima.x;
	}

	integrar();
}

void Bog::danificar(Jogador* pJ) {
	if (pJ) pJ->sofrerDano(1);
}
