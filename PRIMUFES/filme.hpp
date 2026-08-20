#pragma once
#include "conteudo.hpp"

class Filme : public Conteudo {
    private:
        DisponibilidadeIdioma disponibilidadeIdioma;
        int duracao; // duração do filme em minutos
    public:
        /**
         * @brief Constrói um objeto Filme.
         *
         * @param idUnico Identificador único do filme.
         * @param titulo Título do filme.
         * @param tipoAssinatura Tipo de assinatura exigido para acessar o filme.
         * @param anoLancamento Ano de lançamento do filme.
         * @param disponibilidadeIdioma Disponibilidade de idioma do filme.
         * @param duracao Duração do filme em minutos.
         * 
         * @note para chamar o construtor da superclasse, ponha no arquivo .cpp:
         *      Filme(...) : Conteudo(...) { (passar apenas os atributos compartilhados)
         *      }
         */
        Filme(string idUnico, string titulo, TipoAssinatura tipoAssinatura, int anoLancamento, DisponibilidadeIdioma disponibilidadeIdioma, int duracao);

        /**
         * @brief Retorna a disponibilidade de idioma do filme.
         * @return Disponibilidade de idioma como string.
         * @note "DUBLADO" se D
         *       "LEGENDADO" se L
         *       "DUBLADO/LEGENDADO" SE DL
         */
        string getDisponibilidadeIdioma() const;

        /**
         * @brief Retorna a duração do filme em minutos.
         * @return Duração do filme.
         */
        int getDuracao() const;

        /**
         * @brief Imprime os detalhes do filme.
         */
        void imprimirConteudo() const;

        /**
         * @brief Retorna o tipo de conteúdo deste objeto.
         * @return Código do tipo de conteúdo.
         */
        string getTipoConteudo() const;

        /**
         * @brief Destrutor padrão.
         */
        ~Filme() = default;

};