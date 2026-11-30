#include "Plataforma.h"
#include "Jogador.h"
#include<string>

#include <cmath>
#include <cstdint>
#include <cstdlib>

using namespace Entidades::Obstaculos;

Plataforma::Plataforma() : Plataforma(false) {}

Plataforma::Plataforma(const bool metade) :
	Obstaculo(false),
	altura(37),
	piscando(false),
	tempo(0.f),
	contato(false),
	emCima(false)
{
	float largura = 240.f;
	if (metade) largura = 120.f;
	corpo.setSize(sf::Vector2f(largura, static_cast<float>(altura)));
	setFrame("plataforma");
}

Plataforma::~Plataforma() {}


void Plataforma::executar() {
	if (contato && !emCima) {
		emCima = true;
		if (ativo && !piscando && rand() % 100 < 20) {
			piscando = true;
			tempo = 0.f;
		}
	}
	else if (!contato) {
		emCima = false;
	}
	contato = false;

	if (piscando) {
		tempo += getDt();
		if (tempo >= 1.5f) {
			piscando = false;
			ativo = false;
			tempo = 0.f;
		}
	}
	else if (!ativo) {
		tempo += getDt();
		if (tempo >= 3.f)
			ativo = true;
	}

	int alfa = 0;
	if (ativo) alfa = 255;
	std::string nome = "plataforma";
	if (getTamanho().x < 200.f) nome = "plataforma_metade";
	if (piscando && (static_cast<int>(tempo / 0.15f) % 2) != 0) nome = nome + "_piscando";
	setFrame(nome);
	corpo.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(alfa)));
}

void Plataforma::obstaculizar(Personagens::Jogador* pJ) {
	if (!pJ) return; //
	if (pJ->getVelocidade().y < 0.f) return;
	bloquear(pJ);

	const float pes = pJ->getPosicao().y + pJ->getTamanho().y;
	if (std::fabs(pes - posicao.y) < 1.f) contato = true;
}

void Plataforma::salvar(std::ostream& buffer) { //
	buffer << "plataforma "; //
	salvarDataBuffer(buffer); //
	buffer << piscando << " " << tempo << "\n"; //
} //

void Plataforma::recuperar(std::istream& buffer) { //
	recuperarDataBuffer(buffer); //
	buffer >> piscando >> tempo; //
} //
