#pragma once

#include "conteudo.hpp"
#include <string>

using namespace std;

class Avaliacao {
    private:
        string idUnicoConteudo; // ID único do conteúdo avaliado
        int nota;
        string cpfAvaliador; // CPF do usuário que fez a avaliação
    public:
        /**
         * @brief Constrói uma avaliação para um conteúdo.
         * @param idUnicoConteudo Identificador único do conteúdo avaliado.
         * @param nota Nota atribuída ao conteúdo.
         * @param cpfAvaliador CPF do usuário que realizou a avaliação.
         */
        Avaliacao(string idUnicoConteudo, int nota, string cpfAvaliador);

        /**
         * @brief Destrutor padrão.
         */
        ~Avaliacao() = default;

        /**
         * @brief Retorna a nota atribuída à avaliação.
         * @return Nota da avaliação.
         */
        int getNota() const;

        /**
         * @brief Retorna o CPF do usuário que realizou a avaliação.
         * @return CPF do avaliador.
         */
        string getCpfAvaliador() const;

        /**
         * @brief Retorna o ID único do conteúdo avaliado.
         * @return ID único do conteúdo.
         */
        string getIdUnicoConteudo() const;
};