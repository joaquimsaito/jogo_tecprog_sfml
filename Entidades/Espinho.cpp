#include "Espinho.h"
#include "Jogador.h"

using namespace Entidades::Obstaculos;

Espinho::Espinho() : Espinho(1) {}

Espinho::Espinho(const short int nivelDanosidade) :
	Obstaculo(true),
	danosidade(nivelDanosidade),
	contato(false)
{
	corpo.setSize(sf::Vector2f(68.f, 36.f));
	setFrame("espinhos");
}

Espinho::~Espinho() {}


void Espinho::executar() {
	if (contato) {
		if (danosidade < 5) danosidade++;
		contato = false;
	}
}
void Espinho::obstaculizar(Personagens::Jogador* pJ) {
	if (!pJ) return; //
	bloquear(pJ);

	const float centroJogador = pJ->getPosicao().x + pJ->getTamanho().x / 2.f;
	const float centroEspinho = posicao.x + getTamanho().x / 2.f;
	float empurrao = 100.f + 40.f * danosidade;
	if (centroJogador < centroEspinho) empurrao = -empurrao;
	const int vidas = pJ->getNumVidas();
	pJ->sofrerDano(1, empurrao);
	if (pJ->getNumVidas() < vidas) contato = true;
}

void Espinho::salvarDataBuffer(std::ostream& buffer) const { //
	Obstaculo::salvarDataBuffer(buffer); //
	buffer << danosidade << " "; //
} //

void Espinho::recuperarDataBuffer(std::istream& buffer) { //
	Obstaculo::recuperarDataBuffer(buffer); //
	buffer >> danosidade; //
} //

void Espinho::salvar(std::ostream& buffer) { //
	buffer << "espinho "; //
	salvarDataBuffer(buffer); //
	buffer << "\n"; //
} //

void Espinho::recuperar(std::istream& buffer) { //
	recuperarDataBuffer(buffer); //
} //
