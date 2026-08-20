#ifndef TOKENIZER_H_
#define TOKENIZER_H_

#include <sstream>
#include <string>
#include <vector>

using namespace std;

/**
 * @brief Classe para separar uma string em tokens usando um caractere delimitador.
 */
class Tokenizer {
	/** Fluxo com o conteúdo da string a ser dividido. */
	stringstream stream;

	/** Caractere separador utilizado para dividir os tokens. */
	char separator;

public:
	/**
	 * @brief Cria um Tokenizer para a string fornecida.
	 * @param str String de entrada que será tokenizada.
	 * @param separator Caractere usado como delimitador entre tokens.
	 */
	Tokenizer(const string& str, char separator);

	/**
	 * @brief Destrutor virtual padrão.
	 */
	virtual ~Tokenizer() { }

	/**
	 * @brief Verifica se ainda existe outro token a ser lido.
	 * @return true se houver outro token disponível, false caso contrário.
	 */
	bool hasNext();

	/**
	 * @brief Retorna o próximo token disponível.
	 * @return Próximo token como string.
	 */
	const string next();

	/**
	 * @brief Retorna todos os tokens restantes como um vetor de strings.
	 * @return Vetor com os tokens que ainda não foram lidos.
	 */
	vector<string> remaining();
};

/**
 * @brief Remove espaços em branco à esquerda de uma string.
 * @param s String de entrada.
 * @return Nova string sem espaços à esquerda.
 */
std::string lstrip(const std::string& s);

/**
 * @brief Remove espaços em branco à direita de uma string.
 * @param s String de entrada.
 * @return Nova string sem espaços à direita.
 */
std::string rstrip(const std::string& s);

/**
 * @brief Remove espaços em branco nas duas extremidades de uma string.
 * @param s String de entrada.
 * @return Nova string sem espaços à esquerda e à direita.
 */
std::string strip(const std::string& s);

#endif