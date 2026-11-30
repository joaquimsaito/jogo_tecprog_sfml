#include "Gerenciador_Grafico.h"
#include "../Ente.h"
#include<optional>
#include <fstream>
#include <iostream>

using namespace Gerenciadores;

Gerenciador_Grafico::Gerenciador_Grafico() :
	janela(sf::VideoMode(sf::Vector2u(1280u, 720u)), "Bog Jumping", sf::State::Windowed),
	relogio(),
	dt(0.f),
	fonte(),
	fonteCarregada(false),
	folha(),
	frames(),
	texturas(),
	fundo(sf::Vector2f(1280.f, 720.f)),
	entrada(),
	escape(false)
{
	janela.setFramerateLimit(60);

	fonteCarregada = fonte.openFromFile(caminho("fonte.ttf")) ||
		fonte.openFromFile("C:/Windows/Fonts/arial.ttf");
	if (fonteCarregada) fonte.setSmooth(false);
	else std::cerr << "Fonte nao encontrada (assets/fonte.ttf); textos nao serao exibidos." << std::endl;

	if (folha.loadFromFile(caminho("sprites.png"))) registrarFrames();
	else std::cerr << "Folha de sprites nao encontrada (assets/sprites.png); usando retangulos." << std::endl;

	carregarTextura("cenario1", "cenario.png");
	carregarTextura("cenario2", "cenario2.png");
	carregarTextura("chao1", "chao.png");
	carregarTextura("chao2", "chao2.png");
}

Gerenciador_Grafico::~Gerenciador_Grafico() {}

void Gerenciador_Grafico::desenharEnte(Ente* pE) {
	if (pE) {
		sf::Drawable* pFig = pE->getFigura();
		if (pFig)
			janela.draw(*pFig);
	}
}

void Gerenciador_Grafico::tratarEventos() {
	entrada.clear();
	escape = false;
	while (const std::optional<sf::Event> evento = janela.pollEvent()) {
		if (evento->is<sf::Event::Closed>())
			janela.close();
		else if (const sf::Event::TextEntered* pTexto = evento->getIf<sf::Event::TextEntered>()) {
			if (pTexto->unicode < 128) entrada += static_cast<char>(pTexto->unicode);
		}
		else if (const sf::Event::KeyPressed* pTecla = evento->getIf<sf::Event::KeyPressed>()) {
			if (pTecla->code == sf::Keyboard::Key::Escape) escape = true;
		}
	}
}

void Gerenciador_Grafico::limpar() {
	janela.clear(sf::Color(30, 30, 45));
}

void Gerenciador_Grafico::mostrar() {
	janela.display();
}

void Gerenciador_Grafico::atualizarTempo() {
	dt = relogio.restart().asSeconds();
	if (dt > 0.05f)
		dt = 0.05f;
}

const bool Gerenciador_Grafico::janelaAberta() const {
	return janela.isOpen();
}

const sf::Vector2u Gerenciador_Grafico::getTamanhoJanela() const {
	return janela.getSize();
}

const float Gerenciador_Grafico::getDeltaTime() const {
	return dt;
}

const std::string Gerenciador_Grafico::caminho(const std::string& arquivo) const {
	std::ifstream teste("assets/" + arquivo);
	if (teste) return "assets/" + arquivo;
	return "../assets/" + arquivo;
}

void Gerenciador_Grafico::registrarFrames() {
	registrarFrame("bog_right", 140, 16, 88, 68);
	registrarFrame("bog_idle", 528, 16, 88, 68);
	registrarFrame("bog_left", 924, 16, 88, 68);
	registrarFrame("bog_dead", 1296, 20, 88, 68);
	registrarFrame("zlurp_right", 128, 124, 140, 136);
	registrarFrame("zlurp_idle", 512, 124, 140, 136);
	registrarFrame("zlurp_left", 884, 124, 140, 136);
	registrarFrame("zlurp_dead", 1280, 124, 140, 136);
	registrarFrame("glorp_right", 32, 292, 296, 256);
	registrarFrame("glorp_idle", 428, 292, 296, 256);
	registrarFrame("glorp_left", 824, 292, 296, 256);
	registrarFrame("glorp_dead", 1196, 292, 296, 256);
	registrarFrame("jogador1_right", 132, 576, 116, 156);
	registrarFrame("jogador1_idle", 524, 576, 116, 156);
	registrarFrame("jogador1_left", 904, 576, 116, 156);
	registrarFrame("jogador1_dead", 1292, 576, 116, 156);
	registrarFrame("jogador2_right", 136, 756, 120, 156);
	registrarFrame("jogador2_idle", 524, 756, 120, 156);
	registrarFrame("jogador2_left", 896, 756, 120, 156);
	registrarFrame("jogador2_dead", 1292, 756, 120, 156);
	registrarFrame("plataforma", 12, 950, 352, 54);
	registrarFrame("plataforma_piscando", 388, 950, 352, 54);
	registrarFrame("plataforma_metade", 764, 950, 176, 54);
	registrarFrame("plataforma_metade_piscando", 964, 950, 176, 54);
	registrarFrame("gelatina", 1164, 988, 264, 44);
	registrarFrame("espinhos", 1452, 960, 136, 72);
	registrarFrame("projetil", 1616, 976, 60, 48);
}

void Gerenciador_Grafico::carregarTextura(const std::string& nome, const std::string& arquivo) {
	if (!texturas[nome].loadFromFile(caminho(arquivo))) texturas.erase(nome);
}

const std::string& Gerenciador_Grafico::getEntrada() const {
	return entrada;
}

const bool Gerenciador_Grafico::getEscape() const {
	return escape;
}

const sf::Texture* Gerenciador_Grafico::getTextura(const std::string& nome) const {
	const std::map<std::string, sf::Texture>::const_iterator it = texturas.find(nome);
	if (it == texturas.end()) return nullptr;
	return &it->second;
}

void Gerenciador_Grafico::aplicarFrame(sf::RectangleShape& corpo, const std::string& nome) const {
	const auto it = frames.find(nome);
	if (it == frames.end()) return;
	corpo.setTexture(&folha);
	corpo.setTextureRect(it->second);
}

void Gerenciador_Grafico::desenharCenario(const std::string& nome) {
	const sf::Texture* pTex = getTextura(nome);
	if (!pTex) return;
	fundo.setTexture(pTex, true);
	janela.draw(fundo);
}

void Gerenciador_Grafico::registrarFrame(const std::string& nome, const int x, const int y, const int w, const int h) {
	frames[nome] = sf::IntRect(sf::Vector2i(x, y), sf::Vector2i(w, h));
}

void Gerenciador_Grafico::desenharTexto(const std::string& texto, const sf::Vector2f& pos, const unsigned int tamanho, const sf::Color& cor) {
	if (!fonteCarregada) return;
	sf::Text t(fonte, texto, tamanho);
	t.setFillColor(cor);
	t.setPosition(pos);
	janela.draw(t);
}

void Gerenciador_Grafico::fechar() {
	if (janela.isOpen())
		janela.close();
}
