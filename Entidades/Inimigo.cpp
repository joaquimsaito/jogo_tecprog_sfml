#include "Inimigo.h"

#include <cstdlib>

using namespace Entidades::Personagens;

Inimigo::Inimigo() : Inimigo(1, 1) {}

Inimigo::Inimigo(const int nivelMaldade, const int vidas) :
	Personagem(vidas),
	nivel_maldade(nivelMaldade),
	direcao(true),
	neutralizado(false)
{
	if (rand() % 2 == 0) direcao = false;
}

Inimigo::~Inimigo() {}


const bool Inimigo::getNeutralizado() const {
	return neutralizado;
}

void Inimigo::inverterDirecao() {
	direcao = !direcao;
}

const bool Inimigo::neutralizar() {
	if (neutralizado) return false;

	num_vidas--;
	if (num_vidas <= 0) {
		num_vidas = 0;
		neutralizado = true;
		velocidade.x = 0.f;
	}
	return neutralizado;
}

void Inimigo::salvarDataBuffer(std::ostream& buffer) const { //
	Personagem::salvarDataBuffer(buffer); //
	buffer << nivel_maldade << " " << direcao << " "; //
} //

void Inimigo::recuperarDataBuffer(std::istream& buffer) { //
	Personagem::recuperarDataBuffer(buffer); //
	buffer >> nivel_maldade >> direcao; //
	neutralizado = !estaVivo(); // sai junto com neutralizado (Etapa 4.1)
} //
