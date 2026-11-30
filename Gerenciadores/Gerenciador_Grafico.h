#pragma once

#include <SFML/Graphics.hpp>
#include<string>
#include<map>

class Ente;

namespace Gerenciadores {
	class Gerenciador_Grafico {
	private:
		sf::RenderWindow janela;
		sf::Clock relogio;
		float dt;

		sf::Font fonte;
		bool fonteCarregada;

		sf::Texture folha;
		std::map<std::string, sf::IntRect> frames;
		void registrarFrame(const std::string& nome, const int x, const int y, const int w, const int h);
		void registrarFrames();

		std::map<std::string, sf::Texture> texturas;
		sf::RectangleShape fundo;
		std::string entrada;
		bool escape;

		const std::string caminho(const std::string& arquivo) const;
		void carregarTextura(const std::string& nome, const std::string& arquivo);
	public:
		Gerenciador_Grafico();
		~Gerenciador_Grafico();

		void desenharEnte(Ente* pE);
		void tratarEventos();
		void atualizarTempo();
		void limpar();
		void mostrar();
		void fechar();

		const bool janelaAberta() const;
		const float getDeltaTime() const;
		const sf::Vector2u getTamanhoJanela() const;
		const std::string& getEntrada() const;
		const bool getEscape() const;
		const sf::Texture* getTextura(const std::string& nome) const;

		void aplicarFrame(sf::RectangleShape& corpo, const std::string& nome) const;
		void desenharCenario(const std::string& nome);
		void desenharTexto(const std::string& texto, const sf::Vector2f& pos, const unsigned int tamanho, const sf::Color& cor);
	};
}
