#pragma once
#include "conteudo.hpp"

class Jogo : public Conteudo {
    private:
        int duracaoEst; //duracao estimada pra completar
        string categoria;
        string desenvolvedora;
    public:
        Jogo(string idUnico, string titulo, TipoAssinatura tipoAssinatura, int anoLancamento, int duracaoEst, string categoria, string desenvolvedora);

        string getCategoria() const;

        string getDesenvolvedora() const;

        //as 3 proximas sao herdadas da classe pai (override)
        int getDuracao() const override;

        void imprimirConteudo() const override;

        string getTipoConteudo() const override;

        /**
         * @brief Destrutor padrão.
         */
        ~Jogo() = default;

};