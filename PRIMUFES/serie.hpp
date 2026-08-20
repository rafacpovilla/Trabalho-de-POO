#pragma once
#include "conteudo.hpp"

class Serie : public Conteudo {
    private:
        DisponibilidadeIdioma disponibilidadeIdioma;
        int duracaoEp; //duracao por cada episodio
        int numEp;  //numero de episodios
    public:
        Serie(string idUnico, string titulo, TipoAssinatura tipoAssinatura, int anoLancamento, int duracaoEp, int numEp, DisponibilidadeIdioma disponibilidadeIdioma);

        string getDisponibilidadeIdioma() const;

        //as 3 proximas sao herdadas da classe pai (override)
        int getDuracao() const override;

        void imprimirConteudo() const override;

        string getTipoConteudo() const override;

        /**
         * @brief Destrutor padrão.
         */
        ~Serie() = default;

};