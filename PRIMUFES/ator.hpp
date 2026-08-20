#pragma once

#include <string>

using namespace std;

// Define tipo enumerado TipoAssinatura
// As variáveis deste tipo só podem assumir os 2 valores definidos abaixo:
typedef enum { PADRAO, PREMIUM } TipoAssinatura; // A ser usada no usuario

/// @brief Classe base para atores do sistema.
///
/// A classe Ator encapsula dados comuns a todos os atores,
/// incluindo nome, identificador único, nome de usuário e senha.
class Ator {
    protected:
        string nome;
        string idUnico;
        string nomeUsuario;
        string senha;
    public:

        /// @brief Construtor da classe Ator.
        /// @param nome Nome completo do ator.
        /// @param idUnico Identificador único do ator.
        /// @param nomeUsuario Nome de usuário para login.
        /// @param senha Senha do ator.
        Ator(string nome, string idUnico, string nomeUsuario, string senha);

        /// @brief Retorna o nome do ator.
        /// @return Nome do ator.
        string getNome();

        /// @brief Retorna o nome de usuário do ator.
        /// @return Nome de usuário.
        string getNomeUsuario();

        /// @brief Verifica se a senha fornecida corresponde à senha do ator.
        /// @param senha Senha a ser verificada.
        /// @return true se coincidir, false caso contrário.
        bool checaSenha(string senha) const; // const indica que o objeto não será modificado por este método.

        bool checaIdentificadorUnico(string idUnico) const; // Método para verificar se o idUnico fornecido corresponde ao do ator.

        bool checaNomeUsuario(string nomeUsuario) const; // Método para verificar se o nome de usuário fornecido corresponde ao do ator.

        /// @brief Destrutor virtual da classe base.
        virtual ~Ator() = default; // Método que força a classe a ser abstrata; NÃO DEVE SER IMPLEMENTADO, apenas declarado.
};