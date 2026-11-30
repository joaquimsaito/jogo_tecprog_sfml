#include "Bog.h"
#include "Jogador.h"

using namespace Entidades::Personagens;

Bog::Bog() : Bog(1) {}

Bog::Bog(const int nivelMaldade) :
	Inimigo(nivelMaldade, 4),
	velocidadeBase(100.f),
	passo(15.f)
{
	corpo.setSize(sf::Vector2f(44.f, 34.f));
	setFrame("bog_right");
	setVelocidadeMaxima(sf::Vector2f(velocidadeBase + nivelMaldade * passo, 900.f));
}

Bog::~Bog() {}


void Bog::executar() {
	if (neutralizado) integrar();
	else {
		if ((velocidade.x > 0.f && !direcao) || (velocidade.x < 0.f && direcao)) { //
			const float base = velocidadeBase + nivel_maldade * passo; //
			if (direcao) velocidadeMaxima.x = base * 1.1f; //
			else velocidadeMaxima.x = base * 0.9f; //
		} //
		mover();
	}
	atualizarFrame();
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

void Bog::atualizarFrame() {
	if (neutralizado) setFrame("bog_dead");
	else if (direcao) setFrame("bog_right");
	else setFrame("bog_left");
}

void Bog::salvar(std::ostream& buffer) { //
	buffer << "bog "; //
	salvarDataBuffer(buffer); //
	buffer << velocidadeMaxima.x << "\n"; //
} //

void Bog::recuperar(std::istream& buffer) { //
	recuperarDataBuffer(buffer); //
	buffer >> velocidadeMaxima.x; //
} //
