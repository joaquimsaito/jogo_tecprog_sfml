#include "Gerenciador_Grafico.h"
#include "../Ente.h"
#include<optional>
#include <fstream>
#include <iterator>

using namespace Gerenciadores;

Gerenciador_Grafico::Gerenciador_Grafico() :
	pJanela(new sf::RenderWindow(
		sf::VideoMode::getDesktopMode(),
		"Jogo++",
		sf::State::Fullscreen)),
	relogio(),
	dt(0.f),
	fonte(),
	fonteCarregada(false),
	folha(),
	folhaCarregada(false),
	frames()
{
	pJanela->setFramerateLimit(60);
}

Gerenciador_Grafico::~Gerenciador_Grafico() {
	if (pJanela) {
		if (pJanela->isOpen())
			pJanela->close();
		delete pJanela;
		pJanela = nullptr;
	}
}


void Gerenciador_Grafico::desenharEnte(Ente* pE) {
	if (pE && pJanela) {
		sf::Drawable* pFig = pE->getFigura();
		if (pFig)
			pJanela->draw(*pFig);
	}
}

void Gerenciador_Grafico::tratarEventos() {
	while (const std::optional<sf::Event> evento = pJanela->pollEvent()) {
		if (evento->is<sf::Event::Closed>())
			pJanela->close();
	}
}

void Gerenciador_Grafico::limpar() {
	pJanela->clear(sf::Color(30, 30, 45));
}

void Gerenciador_Grafico::mostrar() {
	pJanela->display();
}

void Gerenciador_Grafico::atualizarTempo() {
	dt = relogio.restart().asSeconds();
	if (dt > 0.05f)
		dt = 0.05f;
}

const bool Gerenciador_Grafico::janelaAberta() const {
	return pJanela && pJanela->isOpen();
}

const sf::Vector2u Gerenciador_Grafico::getTamanhoJanela() const {
	return pJanela->getSize();
}

const float Gerenciador_Grafico::getDeltaTime() const { 
	return dt; 
}

const sf::Texture& Gerenciador_Grafico::getFolha() const { 
	return folha; 
}

const bool Gerenciador_Grafico::getFolhaCarregada() const { 
	return folhaCarregada; 
}

const bool Gerenciador_Grafico::carregarFonte(const std::string& caminho) {
	fonteCarregada = fonte.openFromFile(caminho);
	return fonteCarregada;
}

const bool Gerenciador_Grafico::carregarFolha(const std::string& caminho) {
	folhaCarregada = folha.loadFromFile(caminho);
	if (!folhaCarregada) return false;

	registrarFrame("bog_right", 140, 12, 104, 76);
	registrarFrame("bog_idle", 524, 12, 104, 76);
	registrarFrame("bog_left", 908, 12, 104, 76);
	registrarFrame("bog_dead", 1292, 12, 104, 76);
	registrarFrame("zlurp_right", 88, 120, 208, 144);
	registrarFrame("zlurp_idle", 472, 112, 208, 152);
	registrarFrame("zlurp_left", 856, 120, 208, 144);
	registrarFrame("zlurp_dead", 1240, 112, 208, 152);
	registrarFrame("jogador1_right", 124, 576, 136, 156);
	registrarFrame("jogador1_idle", 508, 576, 136, 156);
	registrarFrame("jogador1_left", 892, 576, 136, 156);
	registrarFrame("jogador1_dead", 1276, 576, 136, 156);
	registrarFrame("plataforma", 12, 936, 352, 96);
	registrarFrame("plataforma_piscando", 388, 936, 352, 96);
	registrarFrame("gelatina", 764, 980, 264, 52);

	return true;
}

//cadastra um recorte da folha pelo nome.
void Gerenciador_Grafico::registrarFrame(const std::string& nome, const int x, const int y, const int w, const int h) {
	frames[nome] = sf::IntRect(sf::Vector2i(x, y), sf::Vector2i(w, h));
}

//busca o recorte pelo nome (string); desconhecido = retangulo vazio.
const sf::IntRect Gerenciador_Grafico::getFrame(const std::string& nome) const {
	const std::map<std::string, sf::IntRect>::const_iterator it = frames.find(nome);
	if (it == frames.end()) return sf::IntRect();
	return it->second;
}

void Gerenciador_Grafico::desenharTexto(const std::string& texto, const sf::Vector2f& pos, const unsigned int tamanho, const sf::Color& cor) {
	if (!pJanela || !fonteCarregada) return;
	sf::Text t(fonte, texto, tamanho);
	t.setFillColor(cor);
	t.setPosition(pos);
	pJanela->draw(t);
}

void Gerenciador_Grafico::fechar() {
	if (pJanela && pJanela->isOpen())
		pJanela->close();
}