#include "Fase.h"
#include "../Entidades/Jogador.h"
#include "../Entidades/Chao.h"
#include "../Entidades/Plataforma.h"
#include "../Entidades/Bog.h"
#include "../Entidades/Projetil.h"
#include "../Gerenciadores/Gerenciador_Grafico.h"

#include <SFML/Window/Keyboard.hpp>
#include <cstdlib>
#include <fstream> //
#include <string>

using namespace Fases;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

Fase::Fase() : Fase("", "") {}

Fase::Fase(const std::string& cenario, const std::string& chao) :
	Ente(),
	lista_ents(),
	GC(),
	jogadores(),
	maxPlataformas(5),
	minEnts(3),
	tamanhoMundo(0.f, 0.f),
	pChao(nullptr),
	concluida(false),
	derrota(false),
	confirmada(false),
	pausada(false),
	sairParaMenu(false),
	salva(false), //
	atraso(0.3f),
	nomeCenario(cenario),
	nomeChao(chao)
{
	if (pGG) {
		const sf::Vector2u janela = pGG->getTamanhoJanela();
		tamanhoMundo = sf::Vector2f(static_cast<float>(janela.x), static_cast<float>(janela.y));
	}
	GC.setLimitesMundo(&tamanhoMundo);
	GC.setJogadores(&jogadores);
}

Fase::~Fase() {} //


void Fase::incluirJogador(Jogador* pJ) {
	if (!pJ) return;
	const float x = 100.f + 60.f * static_cast<float>(jogadores.size()); //
	pJ->setPosicao(sf::Vector2f(x, pChao->getPosicao().y - pJ->getTamanho().y)); //
	jogadores.push_back(pJ); //
}

const bool Fase::getConfirmada() const {
	return confirmada;
}

const bool Fase::getSairParaMenu() const {
	return sairParaMenu;
}

int Fase::sortear(const int maxEnts) {
	return minEnts + rand() % (maxEnts - minEnts + 1);
}

void Fase::criarChao() {
	pChao = new Entidades::Chao();
	pChao->ajustarAoMundo(tamanhoMundo);
	pChao->setTextura(nomeChao);
	lista_ents.incluir(pChao);
	GC.setChao(pChao);
}

void Fase::incluirInimigo(Inimigo* pInim) {
	if (!pInim) return;
	const int faixa = static_cast<int>(tamanhoMundo.x) - 400;
	float x = 300.f;
	if (faixa > 0) x += static_cast<float>(rand() % faixa);
	pInim->setPosicao(sf::Vector2f(x, pChao->getPosicao().y - pInim->getTamanho().y));
	lista_ents.incluir(pInim);
	GC.incluirInimigo(pInim);
}

void Fase::incluirObstaculo(Obstaculo* pObs, const sf::Vector2f& pos) {
	if (!pObs) return;
	pObs->setPosicao(pos);
	lista_ents.incluir(pObs);
	GC.incluirObstaculo(pObs);
}

void Fase::incluirNaFaixa(Obstaculo* pObs, const int i, const int quantidade) { //
	if (!pObs) return; //
	const float faixa = tamanhoMundo.x * 0.65f / quantidade; //
	const float x = tamanhoMundo.x * 0.3f + (i + 0.5f) * faixa - pObs->getTamanho().x / 2.f; //
	incluirObstaculo(pObs, sf::Vector2f(x, pChao->getPosicao().y - pObs->getTamanho().y)); //
} //

void Fase::incluirProjetil(Entidades::Projetil* pProj) {
	if (!pProj) return;
	lista_ents.incluir(pProj);
	GC.incluirProjetil(pProj);
}

void Fase::criarBogs(const int maximo, const int nivelMinimo) { //
	const int quantidade = sortear(maximo); //
	for (int i = 0; i < quantidade; i++)
		incluirInimigo(new Bog(nivelMinimo + rand() % (6 - nivelMinimo))); // nivel de nivelMinimo a 5
}

void Fase::criarPlataformas() {
	const int quantidade = sortear(maxPlataformas);
	for (int i = 0; i < quantidade; i++) {
		Plataforma* pPlat = new Plataforma(rand() % 100 < 30);
		const float x = (i + 1) * tamanhoMundo.x / (quantidade + 1) - pPlat->getTamanho().x / 2.f;
		const float y = pChao->getPosicao().y - 160.f - (i % 2) * 150.f;
		incluirObstaculo(pPlat, sf::Vector2f(x, y));
	}
}

void Fase::criarCenario(const bool recuperar) { //
	criarChao();
	if (recuperar) return; // o restante vem do jogada.sav
	criarObstaculos();
	criarInimigos();
}

void Fase::executar() {
	const bool fim = concluida || derrota; //
	if (pGG && pGG->getEscape() && !fim) { //
		pausada = !pausada; //
		salva = false; //
	} //

	if (pausada) {
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::M)) sairParaMenu = true;
		else if (!salva && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) { //
			std::ofstream arquivo("jogada.sav"); //
			salvar(arquivo); //
			salva = true; //
		} //
	}
	else if (!fim) atualizar(); //
	else if (atraso > 0.f) atraso -= getDt(); //
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) confirmada = true; //

	desenharFase(); //
}

void Fase::atualizar() { //
	lista_ents.executar();
	for (Jogador* pJ : jogadores) pJ->executar(); //
	GC.executar();

	Inimigo* pCaido = GC.retirarInimigoCaido();
	while (pCaido) {
		lista_ents.remover(pCaido);
		pCaido = GC.retirarInimigoCaido();
	}

	derrota = true; //
	for (Jogador* pJ : jogadores) //
		if (pJ->estaVivo()) derrota = false; //
	concluida = !derrota && GC.todosNeutralizados();
}

void Fase::desenharFase() { //
	if (!pGG) return; //
	pGG->desenharCenario(nomeCenario); //
	lista_ents.desenhar(); //
	for (Jogador* pJ : jogadores) pJ->desenhar(); //
	desenharHUD(); //
	if (pausada || concluida || derrota) desenharAviso(); //
} //

void Fase::desenharHUD() {
	float y = 10.f; //
	for (Jogador* pJ : jogadores) { //
		const std::string linha = pJ->getNome() + "  Vidas: " + std::to_string(pJ->getNumVidas()) + "  Pontos: " + std::to_string(pJ->getPontos()); //
		pGG->desenharTexto(linha, sf::Vector2f(20.f, y), 20, sf::Color::White); //
		y += 32.f; //
	} //
}

void Fase::desenharAviso() { //
	const sf::Vector2u janela = pGG->getTamanhoJanela();
	const float x = static_cast<float>(janela.x) / 2.f - 250.f;
	float y = static_cast<float>(janela.y) * 0.25f; //

	if (pausada) { //
		pGG->desenharTexto("PAUSADO", sf::Vector2f(x, y), 60, sf::Color::Yellow); //
		pGG->desenharTexto("Esc: continuar   S: salvar   M: menu", sf::Vector2f(x, y + 110.f), 30, sf::Color::White); //
		if (salva) pGG->desenharTexto("Jogada salva", sf::Vector2f(x, y + 170.f), 30, sf::Color(120, 220, 120)); //
		return; //
	} //

	std::string titulo = "FASE CONCLUIDA";
	sf::Color cor = sf::Color::Yellow;
	if (derrota) {
		titulo = "FIM DE JOGO";
		cor = sf::Color(255, 90, 90);
	}
	pGG->desenharTexto(titulo, sf::Vector2f(x, y), 60, cor);

	y += 110.f; //
	for (Jogador* pJ : jogadores) { //
		pGG->desenharTexto(pJ->getNome() + ": " + std::to_string(pJ->getPontos()) + " pontos", sf::Vector2f(x, y), 30, sf::Color::White); //
		y += 44.f; //
	} //

	if (atraso <= 0.f)
		pGG->desenharTexto("Enter: continuar", sf::Vector2f(x, y + 30.f), 30, sf::Color(170, 170, 190)); //
}

Entidades::Entidade* Fase::criarEntidade(const std::string& tag, std::istream&) { //
	if (tag == "chao") return pChao; // ja criado por criarCenario(true)
	if (tag == "bog") { //
		Bog* pBog = new Bog(); //
		incluirInimigo(pBog); //
		return pBog; //
	} //
	if (tag == "plataforma") { //
		Plataforma* pPlat = new Plataforma(); //
		incluirObstaculo(pPlat, sf::Vector2f(0.f, 0.f)); // posicao vem do recuperar
		return pPlat; //
	} //
	return nullptr; //
} //

void Fase::salvar(std::ostream& buffer) { //
	buffer << nomeCenario << " " << jogadores.size() << "\n"; // cabecalho, lido pelo Jogo
	for (Jogador* pJ : jogadores) pJ->salvar(buffer); //
	lista_ents.salvar(buffer); //
} //

void Fase::recuperar(std::istream& buffer) { //
	for (Jogador* pJ : jogadores) pJ->recuperar(buffer); //
	std::string tag; //
	while (buffer >> tag) { //
		Entidades::Entidade* pE = criarEntidade(tag, buffer); //
		if (!pE) return; //
		pE->recuperar(buffer); //
	} //
} //
