#pragma once

#include "Entidade.h"

//sim, o chao PRECISA ser entidade e nao obstaculo. Eh um requisito do projeto
namespace Entidades {
    class Chao : public Entidade {
    private:
        // NOVO: altura da faixa do chao; define o tamanho/posicao aplicados em ajustarAoMundo() (atributo especifico do chao).
        float espessura;

    public:
        Chao();
        ~Chao();

        void executar();
        // NOVO: metodo especifico do Chao: cobre a largura do mundo, colado na borda de baixo (Req. 3 "com chao").
        void ajustarAoMundo(const sf::Vector2f& mundo);
    };
}
