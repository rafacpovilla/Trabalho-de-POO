#include "stringUtils.hpp"

Tokenizer::Tokenizer(const string& str, char separator): stream(str) {
	this->separator = separator;
}

/* Indicates if there is another token to read. */
bool Tokenizer::hasNext() {
	// If it's not the end of the stream, there's another token to be read.
	return ! stream.eof();
}

/* Returns the next token. */
const string Tokenizer::next() {
	// Reads the token from the stream, stopping at the separator, and returns.
	string token;
	getline(stream, token, separator);
	return token;
}

/* Returns all the remaining tokens as a vector of strings. */
vector<string> Tokenizer::remaining() {
	vector<string> list;

	// While there are more tokens to read, put them in the list. Then returns the list.
	while (hasNext()) list.push_back(next());
	return list;
}

// Global whitespace characters to look out for
const std::string WHITESPACE = " \n\r\t\f\v";

std::string lstrip(const std::string& s)
{
    size_t start = s.find_first_not_of(WHITESPACE);
    return (start == std::string::npos) ? "" : s.substr(start);
}

std::string rstrip(const std::string& s)
{
    size_t end = s.find_last_not_of(WHITESPACE);
    return (end == std::string::npos) ? "" : s.substr(0, end + 1);
}

std::string strip(const std::string& s)
{
    return rstrip(lstrip(s));
}