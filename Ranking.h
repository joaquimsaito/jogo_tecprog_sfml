#pragma once //

#include <functional> //
#include <iostream> //
#include <map> //
#include <string> //
#include "Ente.h" //

class Ranking : public Ente { //
private: //
    std::multimap<int, std::string, std::greater<int> > pontuacoes; //

    void gravar(); //
public: //
    Ranking(); //
    ~Ranking(); //

    void incluir(const int pontos, const std::string& nome); //

    void executar(); //

    friend std::ostream& operator<<(std::ostream& saida, const Ranking& r); //
    friend std::istream& operator>>(std::istream& entrada, Ranking& r); //
}; //
