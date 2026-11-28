#include "Plataforma.h"
#include "Jogador.h"

#include <cmath>
#include <cstdlib>

using namespace Entidades::Obstaculos;

Plataforma::Plataforma(const bool metade) :
	Obstaculo(false),
	altura(30),
	estado(ESTAVEL),
	tempoEstado(0.f),
	contato(false),
	emCima(false)
{
	corpo.setSize(sf::Vector2f(metade ? 100.f : 200.f, static_cast<float>(altura)));
	corpo.setFillColor(sf::Color::White);
}

Plataforma::~Plataforma() {}


void Plataforma::executar() {
	//executar eh diferente das demais classes: roda o ciclo de piscar, sumir e reaparecer
	//obstaculizar so marca o contato (quem pisa); o sorteio e os tempos ficam aqui

	if (contato && !emCima) {
		emCima = true;
		if (estado == ESTAVEL && rand() % 100 < 40) {
			estado = PISCANDO;
			tempoEstado = 0.f;
		}
	}
	else if (!contato) {
		emCima = false;
	}
	contato = false;

	if (estado != ESTAVEL) {
		tempoEstado += getDt();
		if (estado == PISCANDO && tempoEstado >= 1.5f) {
			estado = AUSENTE;
			tempoEstado = 0.f;
			ativo = false; //quem estava em cima passa a cair
		}
		else if (estado == AUSENTE && tempoEstado >= 3.f) {
			estado = ESTAVEL;
			tempoEstado = 0.f;
			ativo = true; //reaparece
		}
	}

	//a entidade eh desenhada pela lista; o piscar/sumir eh feito pela opacidade do corpo
	bool visivel = ativo;
	if (estado == PISCANDO)
		visivel = (static_cast<int>(tempoEstado / 0.15f) % 2) == 0;
	corpo.setFillColor(sf::Color(255, 255, 255, visivel ? 255 : 0));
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
