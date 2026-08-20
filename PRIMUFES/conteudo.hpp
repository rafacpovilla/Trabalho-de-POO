#pragma once

#include <string>
#include "ator.hpp" // só por causa do TipoAssinatura...

// Define tipo enumerado DisponibilidadeIdioma
// As variáveis deste tipo só podem assumir os 3 valores definidos abaixo:
typedef enum { D, L, DL } DisponibilidadeIdioma;

using namespace std;

class Conteudo {
    private:
        string idUnico;
        string titulo;
        TipoAssinatura tipoAssinatura;
        int anoLancamento;
    public:
        /**
         * @brief Constrói um conteúdo genérico.
         *
         * @param idUnico Identificador único do conteúdo.
         * @param titulo Título do conteúdo.
         * @param tipoAssinatura Tipo de assinatura exigido para acesso.
         * @param anoLancamento Ano de lançamento do conteúdo.
         *
         * @note Como a classe é abstrata (possui métodos virtuais), este construtor só pode ser
         *       chamado apenas pelos construtores das subclasses de Conteudo.
         */
        Conteudo(string idUnico, string titulo, TipoAssinatura tipoAssinatura, int anoLancamento);

        /**
         * @brief Retorna o identificador único do conteúdo.
         * @return Identificador único.
         */
        string getIdUnico() const;

        /**
         * @brief Retorna o título do conteúdo.
         * @return Título do conteúdo.
         */
        string getTitulo() const;

        /**
         * @brief Verifica se o identificador fornecido corresponde ao identificador deste conteúdo.
         * @param idUnico Identificador a ser comparado.
         * @return true se os identificadores coincidirem, false caso contrário.
         */
        bool checaIdUnico(string idUnico) const;

        /**
         * @brief Verifica se o título deste conteúdo começa com o prefixo fornecido.
         * @param prefixo Prefixo a ser verificado.
         * @return true se o título começar com o prefixo, false caso contrário.
         */
        bool checaTituloPorPrefixo(string prefixo) const;

        /**
         * @brief Retorna o tipo de assinatura necessário para acessar este conteúdo.
         * @return Tipo de assinatura.
         */
        TipoAssinatura getTipoAssinatura() const;

        /**
         * @brief Retorna o ano de lançamento do conteúdo.
         * @return Ano de lançamento.
         */
        int getAnoLancamento() const;

        /**
         * @brief Retorna a duração do conteúdo em minutos.
         * @return Duração em minutos.
         * @note Método virtual puro; deve ser implementado pelas subclasses.
         */
        virtual int getDuracao() const = 0;

        /**
         * @brief Imprime os detalhes do conteúdo.
         * @note Método virtual puro; deve ser implementado pelas subclasses.
         */
        virtual void imprimirConteudo() const = 0;

        /**
         * @brief Retorna o código do tipo de conteúdo.
         * @return Código do tipo de conteúdo (por exemplo, "F" para filme, "S" para série, "J" para jogo).
         * @note Método virtual puro; deve ser implementado pelas subclasses.
         */
        virtual string getTipoConteudo() const = 0;

        /**
         * @brief Destrutor virtual padrão.
         */
        virtual ~Conteudo() = default;

};