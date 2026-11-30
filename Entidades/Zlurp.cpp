#include "Zlurp.h"
#include "Jogador.h"

using namespace Entidades::Personagens;

Zlurp::Zlurp() : Zlurp(1) {}

Zlurp::Zlurp(const int nivelMaldade) :
	Inimigo(nivelMaldade, 5),
	tamanho(68),
	tempoParado(0.f),
	intervaloPulo(3.f - 0.4f * nivelMaldade)
{
	corpo.setSize(sf::Vector2f(70.f, static_cast<float>(tamanho)));
	setFrame("zlurp_right");
	setVelocidadeMaxima(sf::Vector2f(0.f, 900.f));
}

Zlurp::~Zlurp() {}


void Zlurp::executar() {
	if (neutralizado) {
		integrar();
	}
	else {
		tempoParado += getDt();
		mover();
	}
	atualizarFrame();
}

void Zlurp::mover() {
	velocidade.x = 80.f;
	if (!direcao) velocidade.x = -80.f;

	if (noChao && tempoParado >= intervaloPulo) {
		velocidade.y = -(350.f + 40.f * nivel_maldade);
		tempoParado = 0.f;
		noChao = false;
	}
	integrar();
}

void Zlurp::danificar(Jogador* pJ) {
	if (!pJ) return;

	const float centroJogador = pJ->getPosicao().x + pJ->getTamanho().x / 2.f;
	const float centroZlurp = posicao.x + getTamanho().x / 2.f;
	float empurrao = 300.f;
	if (centroJogador < centroZlurp) empurrao = -300.f;
	pJ->sofrerDano(2, empurrao);
}

void Zlurp::atualizarFrame() {
	if (neutralizado) setFrame("zlurp_dead");
	else if (direcao) setFrame("zlurp_right");
	else setFrame("zlurp_left");
}

void Zlurp::salvar(std::ostream& buffer) { //
	buffer << "zlurp "; //
	salvarDataBuffer(buffer); //
	buffer << tempoParado << "\n"; //
} //

void Zlurp::recuperar(std::istream& buffer) { //
	recuperarDataBuffer(buffer); //
	buffer >> tempoParado; //
	intervaloPulo = 3.f - 0.4f * nivel_maldade; //
} //
