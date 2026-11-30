#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include<string>
#include<map>

class Ente;

namespace Gerenciadores {
	class Gerenciador_Grafico {
	private:
		sf::RenderWindow* pJanela;
		sf::Clock relogio;
		float dt;

		sf::Font fonte;
		bool fonteCarregada;

		sf::Texture folha;
		std::map<std::string, sf::IntRect> frames;
		void registrarFrame(const std::string& nome, const int x, const int y, const int w, const int h);

		std::map<std::string, sf::Texture> texturas;
		sf::RectangleShape fundo;
		std::string entrada; //
		bool escape; //
	public:
		Gerenciador_Grafico();
		~Gerenciador_Grafico();

		void desenharEnte(Ente* pE);
		void tratarEventos();
		void limpar();
		void mostrar();
		void atualizarTempo();

		const bool janelaAberta() const;
		const float getDeltaTime() const;
		const sf::Vector2u getTamanhoJanela() const;
		const bool carregarFonte(const std::string& caminho);
		const bool carregarFolha(const std::string& caminho);
		const bool carregarTextura(const std::string& nome, const std::string& arquivo);

		const sf::Texture& getFolha() const;
		const sf::IntRect getFrame(const std::string& nome) const;
		const sf::Texture* getTextura(const std::string& nome) const;
		const std::string& getEntrada() const; //
		const bool getEscape() const; //

		void desenharCenario(const std::string& nome);
		void desenharTexto(const std::string& texto, const sf::Vector2f& pos, const unsigned int tamanho, const sf::Color& cor);
		void fechar();



	};
}
