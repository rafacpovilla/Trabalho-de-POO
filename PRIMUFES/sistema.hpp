#pragma once
#include <vector>
#include <string>
#include "ator.hpp"
#include "conteudo.hpp"
#include "avaliacao.hpp"

using namespace std;

class Sistema{
    private:
        vector<Ator*> atores;   //usuario e distribuidor
        vector<Conteudo*> conteudos;   //filme, serie e jogo
        vector<Avaliacao*> avaliacoes;  //todas as avaliacoes feitas no sistema

        //metodos auxiliares privados
        Ator* buscaAtor(const string& idUnico) const;   //por id
        string buscaNomeDistribuidor(Conteudo *conteudo) const;  //busca nome do distribuidor por conteudo
        string calculaMedia(const string& idConteudo) const;
    
    public:
        Sistema();

        //carrega a base de dados a partir do diretorio fornecido
        void iniciaSistema(const string& caminhoDir);

        //funcionalidade 1 - leitura de atores.txt
        void carregaAtores(const string& caminhoArq);

        //funcionalidade 2 - leitura de conteudo.txt
        void carregaConteudos(const string& caminhoArq);

        //funcionalidade 3
        void consultaDistribuidor(const string& cnpj);
        void consultaConteudos(const string& comando, const string& prefixo) const;

        //funcionalidade 4
        void relatorioListaReprod(const string& cpf) const;

        //funcionalidade 5
        void adicionaConteudoReprod(const string& cpf, const string& idConteudo);

        //funcionalidade 6
        void removeConteudoReprod(const string& cpf, const string& idConteudo);

        //funcionalidade 7
        void consomeConteudoReprod(const string& cpf);

        ~Sistema();
};