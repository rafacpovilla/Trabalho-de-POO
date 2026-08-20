#pragma once
#include "ator.hpp"
#include "conteudo.hpp"
#include <vector>
#include <string>

class Usuario : public Ator{
    private:
        string dataNasc;
        int numProdCons;
        int numAvaReal;
        int totalMinCons;
        vector<Conteudo*> listReprod; //lista de reproducao pra serem consumidos
        vector<string> listIds; //lista de ids ja consumidos
        TipoAssinatura tipoAssinatura; 
    
    public:
        Usuario(string nome, string idUnico, string nomeUsuario, string senha, string dataNasc, TipoAssinatura tipoAssinatura);
        
        string getDataNascimento() const;
        int getNumProdutosConsumidos() const;
        int getNumAvaliacoesRealizadas() const;
        int getTotalMinutosConsumidos() const;
        //"Esta função é apenas para leitura (const no final), e ela vai retornar o acesso direto (&) ao vetor privado original, mas de um jeito protegido que impede alterações externas (const no início)."
        const vector<Conteudo*>& getListaReproducao() const;
        const vector<string>& getListaIdsConsumidos() const;
        TipoAssinatura getTipoAssinatura() const;

        void adicionarConteudo(Conteudo* conteudo);
        Conteudo* consumirConteudo();  //consome o primeiro
        bool removerConteudo(string idConteudo);

        void registraAvaliacao();   //incrementa o contador

        ~Usuario() = default;
};