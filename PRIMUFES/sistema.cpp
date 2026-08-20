#include <iostream>
#include "sistema.hpp"
#include "stringUtils.hpp"
#include "usuario.hpp"
#include "distribuidor.hpp"
#include "filme.hpp"
#include "serie.hpp"
#include "jogo.hpp"
#include <fstream>
#include <iomanip>  //formatar as duas casas decimais

using namespace std;

    
Sistema::Sistema(){

}

void Sistema::iniciaSistema(const string& caminhoDir){
    carregaAtores(caminhoDir + "atores.txt");
    carregaConteudos(caminhoDir + "conteudos.txt");
}
        
void Sistema::carregaAtores(const string& caminhoArq){
    ifstream arq(caminhoArq);
    if(!arq.is_open()){
        return;
    }

    string linha;
    while(getline(arq, linha)){
        if(linha.empty()){
            continue;
        }

        Tokenizer tok(linha, ';');
        if(!tok.hasNext()){
            continue;
        }

        string tipo = strip(tok.next());
        string nome = strip(tok.next());
        string id = strip(tok.next());
        string usuario = strip(tok.next());
        string senha = strip(tok.next());
        
        if(tipo == "UPA" || tipo == "UPR"){
            string dataNasc = "";
            if(tok.hasNext()){
                dataNasc = strip(tok.next());
            }

            TipoAssinatura ass;
            if(tipo == "UPR"){
                ass = PREMIUM;
            }
            else{
                ass = PADRAO;
            }

            //alocaco dinamica do usuario
            atores.push_back(new Usuario(nome, id, usuario, senha, dataNasc, ass));
        }

        else if(tipo == "DIST"){
            //alocacao dinamica do distribuidor
            atores.push_back(new Distribuidor(nome, id, usuario, senha));
        } 
    }

    arq.close();
}

void Sistema::carregaConteudos(const string& caminhoArq){
    ifstream arq(caminhoArq);
    if(!arq.is_open()){
        return;
    }

    string linha;
    while(getline(arq, linha)){
        if(linha.empty()){
            continue;
        }

        Tokenizer tok(linha, ';');
        if(!tok.hasNext()){
            continue;
        }

        string tipo = strip(tok.next());
        string cnpj = strip(tok.next());
        string id = strip(tok.next());
        string titulo = strip(tok.next());
        int restricao = stoi(strip(tok.next()));
        int ano = stoi(strip(tok.next()));

        TipoAssinatura ass;
        if(restricao == 1){
            ass = PREMIUM;
        }
        else{
            ass = PADRAO;
        }

        Conteudo* novoCont = nullptr;

        //identifica e extrai os campos especificos de cada tipo de midia
        if(tipo == "F"){
            int duracao = stoi(strip(tok.next()));
            string idiomaStr = strip(tok.next());

            DisponibilidadeIdioma idioma;
            if(idiomaStr == "D"){
                idioma = D;
            }
            else if(idiomaStr == "L"){
                idioma = L;
            }
            else{
                idioma = DL;
            }

            novoCont = new Filme(id, titulo, ass, ano, idioma, duracao);
        }

        else if(tipo == "S"){
            int duracaoEp = stoi(strip(tok.next()));
            int numEp = stoi(strip(tok.next()));
            string idiomaStr = strip(tok.next());

            DisponibilidadeIdioma idioma;
            if(idiomaStr == "D"){
                idioma = D;
            }
            else if(idiomaStr == "L"){
                idioma = L;
            }
            else{
                idioma = DL;
            }

            novoCont = new Serie(id, titulo, ass, ano, duracaoEp, numEp, idioma);
        }

        else if(tipo == "J"){
            int duracao = stoi(strip(tok.next()));
            string categoria = strip(tok.next());
            string desenvolvedora = strip(tok.next());

            novoCont = new Jogo(id, titulo, ass, ano, duracao, categoria, desenvolvedora);
        }

        if(novoCont != nullptr){
            //guarda na lista global de conteudos do sistema
            conteudos.push_back(novoCont);

            //vincula o conteudo a lista interna do dono dele via cnpj
            Ator *ator = buscaAtor(cnpj);
            if(ator != nullptr){
                Distribuidor* dist = dynamic_cast<Distribuidor*>(ator);
                if(dist != nullptr){
                    dist->adicionaConteudo(novoCont);
                }
            }
        }
    }

    arq.close();
}

Sistema::~Sistema(){
    for(size_t i = 0; i < atores.size(); i++){
        delete atores[i];
    }

    for(size_t i = 0; i < conteudos.size(); i++){
        delete conteudos[i];
    }

    for(size_t i = 0; i < avaliacoes.size(); i++){
        delete avaliacoes[i];
    }
}

Ator* Sistema::buscaAtor(const string& idUnico) const{
    for(size_t i = 0; i < atores.size(); i++){
        if(atores[i]->checaIdentificadorUnico(idUnico)){
            return atores[i];
        }
    }

    return nullptr;
}

string Sistema::buscaNomeDistribuidor(Conteudo *conteudo) const{
    //o distribuidor é a desenvolvedora do jogo
    // if(conteudo->getTipoConteudo() == "J"){
    //     Jogo *jogo = dynamic_cast<Jogo*>(conteudo);
    //     if(jogo != nullptr){
    //         return jogo->getDesenvolvedora();
    //     }
    // }

    //se for filme ou serie, precisamos achar qual distribuidor possui esse conteudo na lista dele
    for(size_t i = 0; i < atores.size(); i++){
        Distribuidor *dist = dynamic_cast<Distribuidor*>(atores[i]);
        if(dist != nullptr){
            const vector<Conteudo*>& list = dist->getConteudosDisponiveis();
            for(size_t j = 0; j < list.size(); j++){
                if(list[j]->getIdUnico() == conteudo->getIdUnico()){
                    return dist->getNome();  //achou o distribuidor
                }
            }
        }
    }

    return "N/A";
}

string Sistema::calculaMedia(const string& idConteudo) const{
    double soma = 0;
    int cont = 0;

    for(size_t i = 0; i < avaliacoes.size(); i++){
        if(avaliacoes[i]->getIdUnicoConteudo() == idConteudo){
            soma += avaliacoes[i]->getNota();
            cont++;
        }
    }

    //nenhuma avaliacao foi encontrada
    if(cont == 0){
        return "N/A";
    }

    //formata o doubke com duas casas decimais fixas
    stringstream ss;
    ss << fixed << setprecision(2) << (soma / cont);
    return ss.str();
}

void Sistema::consultaDistribuidor(const string& cnpj){
    cout << "# - TIPO; ID; NOME; DURACAO; DISP. IDIOMA; ANO; PRODUTORA; PADRAO/PREMIUM; NOTA" << endl;

    if(cnpj.empty()){
        cout << "NENHUM CONTEUDO ENCONTRADO!" << endl;
        return;
    }

    Ator *ator = buscaAtor(cnpj);
    Distribuidor *dist = dynamic_cast<Distribuidor*>(ator);

    //se o distribuidor nao existir ou nao tiver conteudos
    if(dist == nullptr || dist->getConteudosDisponiveis().empty()){
        cout << "NENHUM CONTEUDO ENCONTRADO!" << endl;
        return;
    }

    const vector<Conteudo*>& list = dist->getConteudosDisponiveis();
    for(size_t i = 0; i < list.size(); i++){
        cout << (i + 1) << " - ";
        list[i]->imprimirConteudo();

        string nota = calculaMedia(list[i]->getIdUnico());
        string tipoAss = "";
        if(list[i]->getTipoAssinatura() == PREMIUM){
            tipoAss = "PREMIUM";
        }
        else{
            tipoAss = "PADRAO";
        }

        //no comando COD, a produtora impressa é o proprio nome do distribuidor buscado
        cout << "; " << dist->getNome() << "; " << tipoAss << "; " << nota << endl;

    }
}

//implementacao das consultas de midias (COF, COS, COJ)
void Sistema::consultaConteudos(const string& comando, const string& prefixo) const{
    //converte o comando para o caractere correspondente do tipo de conteudo
    string tipo = "";
    if(comando == "COF"){
        tipo = "F";
    }
    else if(comando == "COS"){
        tipo = "S";
    }
    else if(comando == "COJ"){
        tipo = "J";
    }

    //imprime cabecalho obrigatorio
    cout << "# - TIPO; ID; NOME; DURACAO; DISP. IDIOMA; ANO; PRODUTORA; PADRAO/PREMIUM; NOTA" << endl;

    int cont = 0; //contador de resultados

    //varre todos os conteudos cadastrados no sistema
    for(size_t i = 0; i < conteudos.size(); i++){
        //verifica se o tipo bate (filme, serie ou jogo)
        if(conteudos[i]->getTipoConteudo() == tipo){
            //verifica se o prefixo bate ou se foi busca vazia
            if(prefixo.empty() || conteudos[i]->checaTituloPorPrefixo(prefixo)){
                cont++;

                //imprime o numero do contador inicial
                cout << cont << " - ";

                //chama a impressao base da propria classe (ate o ano)
                conteudos[i]->imprimirConteudo();

                //completa o resto dos campos exigidos no cabecalho
                string produtora = buscaNomeDistribuidor(conteudos[i]);
                string nota = calculaMedia(conteudos[i]->getIdUnico());
                string tipoAss = "";
                if(conteudos[i]->getTipoAssinatura() == PREMIUM){
                    tipoAss = "PREMIUM";
                }
                else{
                    tipoAss = "PADRAO";
                }

                cout << "; " << produtora << "; " << tipoAss << "; " << nota << endl;
            }
        }
    }

    if(cont == 0){
        cout << "NENHUM CONTEUDO ENCONTRADO!" << endl;
    }
}

void Sistema::relatorioListaReprod(const string& cpf) const{
    Ator *ator = buscaAtor(cpf);
    Usuario *user = dynamic_cast<Usuario*>(ator);

    if(user == nullptr){
        cout << "CPF " << cpf << " NAO CADASTRADO! OPERACAO NAO PERMITIDA!" <<endl;
        return;
    }

    //pega a lista original por referencia constante
    const vector<Conteudo*>& list = user->getListaReproducao();

    if(list.empty()){
        cout << "LISTA DE REPRODUCAO VAZIA!" << endl;
        cout << "(TOTAL 0 MINUTOS)" << endl;
        return;
    }

    cout << "LISTA DE REPRODUCAO:" << endl;

    int total = 0;
    //varre os conteudos adicionados pelo usuario
    for(size_t i = 0; i < list.size(); i++){
        cout << (i + 1) << " - ";
        list[i]->imprimirConteudo();
        cout << endl;

        total += list[i]->getDuracao();
    }

    cout << "(TOTAL " << total << " MINUTOS)" << endl;
}

void Sistema::adicionaConteudoReprod(const string& cpf, const string& idConteudo){
    Ator *ator = buscaAtor(cpf);
    Usuario *user = dynamic_cast<Usuario*>(ator);

    if(user == nullptr){
        cout << "CPF " << cpf << " NAO CADASTRADO! OPERACAO NAO PERMITIDA!" <<endl;
        return;
    }

    Conteudo *cont = nullptr;
    for(size_t i = 0; i < conteudos.size(); i++){
        if(conteudos[i]->checaIdUnico(idConteudo)){
            cont = conteudos[i];
            break;
        }
    }

    if(cont == nullptr){
        cout << "CONTEUDO COM ID " << idConteudo << " NAO CADASTRADO!" << endl;
        return;
    }

    if(user->getTipoAssinatura() == PADRAO && cont->getTipoAssinatura() == PREMIUM){
        cout << "NAO EH POSSIVEL ADICIONAR O CONTEUDO PREMIUM " << idConteudo << " A CONTA PADRAO DO CPF " << cpf << "!" << endl;
        return;
    }

    user->adicionarConteudo(cont);
    relatorioListaReprod(cpf);
}

void Sistema::removeConteudoReprod(const string& cpf, const string& idConteudo){
    Ator *ator = buscaAtor(cpf);
    Usuario *user = dynamic_cast<Usuario*>(ator);

    if(user == nullptr){
        cout << "CPF " << cpf << " NAO CADASTRADO! OPERACAO NAO PERMITIDA!" <<endl;
        return;
    }

    Conteudo *cont = nullptr;
    for(size_t i = 0; i < conteudos.size(); i++){
        if(conteudos[i]->checaIdUnico(idConteudo)){
            cont = conteudos[i];
            break;
        }
    }

    if(cont == nullptr){
        cout << "CONTEUDO COM ID " << idConteudo << " NAO CADASTRADO!" << endl;
        return;
    }

    bool taNaLista = false;
    const vector<Conteudo*>& listaUser = user->getListaReproducao();

    for(size_t i = 0; i < listaUser.size(); i++){
        if(listaUser[i]->getIdUnico() == idConteudo){
            taNaLista = true;
            break;
        }
    }

    if(taNaLista){
        //remove o conteudo
        user->removerConteudo(idConteudo);
        cout << "O CONTEUDO COM ID " << idConteudo << " FOI REMOVIDO DA LISTA DE REPRODUCAO DO USUARIO " << cpf << "!" << endl; 
    }
    else{
        cout << "O CONTEUDO COM ID " <<idConteudo << " NAO ESTA PRESENTE NA LISTA DE REPRODUCAO DO USUARIO " << cpf << "!" << endl;
    }

    
    //imprime a lista apos remover o conteudo
    relatorioListaReprod(cpf);
}

void Sistema::consomeConteudoReprod(const string& cpf){
    Ator *ator = buscaAtor(cpf);
    Usuario *user = dynamic_cast<Usuario*>(ator);

    if(user == nullptr){
        cout << "CPF " << cpf << " NAO CADASTRADO! OPERACAO NAO PERMITIDA!" <<endl;
        return;
    }

    //verifica se a lista do usuario esta vazia antes de consumir
    Conteudo *cont = user->consumirConteudo();

    if(cont == nullptr){
        cout << "LISTA DO USUARIO" << cpf << " ESTA VAZIA! OPERACAO NAO PERMITIDA!" << endl;
        return;
    }

    cout << "CONTEUDO " << cont->getTitulo() <<  " FOI CONSUMIDO PELO USUARIO " << cpf << "!" << endl;

    cout << "DIGITE UMA NOTA ENTRE 1 E 5:" << endl;

    //se consumiu com sucesso, pega a nota
    string notaStr;
    getline(cin, notaStr);
    int nota = stoi(strip(notaStr));

    avaliacoes.push_back(new Avaliacao(cont->getIdUnico(), nota, cpf));

    cout << "CONTEUDO " << cont->getTitulo() << " AVALIADO COM NOTA " << nota << "!" << endl;
}