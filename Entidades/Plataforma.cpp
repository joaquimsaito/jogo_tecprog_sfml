#include "Plataforma.h"
#include "Jogador.h"

#include <cmath>
#include <cstdint>
#include <cstdlib>

using namespace Entidades::Obstaculos;

Plataforma::Plataforma(const bool metade) :
	Obstaculo(false),
	altura(30),
	piscando(false),
	tempoPiscando(0.f),
	tempoAusente(0.f),
	contato(false),
	emCima(false)
{
	float largura = 200.f;
	if (metade) largura = 100.f;
	corpo.setSize(sf::Vector2f(largura, static_cast<float>(altura)));
	corpo.setFillColor(sf::Color::White);
}

Plataforma::~Plataforma() {}


void Plataforma::executar() {
	//executar eh diferente das demais classes: roda o ciclo de piscar, sumir e reaparecer
	//obstaculizar so marca o contato (quem pisa); o sorteio e os tempos ficam aqui

	if (contato && !emCima) {
		emCima = true;
		if (ativo && !piscando && rand() % 100 < 20) {
			piscando = true;
			tempoPiscando = 0.f;
		}
	}
	else if (!contato) {
		emCima = false;
	}
	contato = false;

	if (piscando) {
		tempoPiscando += getDt();
		if (tempoPiscando >= 1.5f) {
			piscando = false;
			ativo = false; //quem estava em cima passa a cair
			tempoAusente = 0.f;
		}
	}
	else if (!ativo) {
		tempoAusente += getDt();
		if (tempoAusente >= 3.f)
			ativo = true; //reaparece
	}

	//a entidade eh desenhada pela lista; o piscar/sumir eh feito pela opacidade do corpo
	int alfa = 0;
	if (ativo) alfa = 255;
	if (piscando && (static_cast<int>(tempoPiscando / 0.15f) % 2) != 0) alfa = 0;
	corpo.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(alfa)));
}

void Plataforma::obstaculizar(Personagens::Jogador* pJ) {
	//a plataforma deve impedir que o jogador atravesse ela
	//ela deve ter uma chance de piscar e desaparecer, fazendo as entidades em cima dela cairem
	//depois, ela reaparece
	if (!pJ || !ativo) return;
	bloquear(pJ);

	//contato "por cima": os pes do jogador encostam no topo da plataforma
	const float pes = pJ->getPosicao().y + pJ->getTamanho().y;
	if (std::fabs(pes - posicao.y) < 1.f) contato = true;
}
