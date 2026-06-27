#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <thread>
#include <string>
#include <fstream>
using namespace std;

//Struct para representar a carta do jogo
struct Carta
{
    char simbolo;
    bool encontrada;
};

// Estrutura que guarda os dados do jogador
struct Jogador
{
    string nome;
    int pontos;
};

//Função para limpar a tela do terminal
void limparTela()
{
    system("cls");
}

//Para mostrar o tabuleiro na tela
void exibirTabuleiro(
    vector<Carta>& cartas,
    vector<bool>& reveladas)
{
    cout << "\n";

//Percorre todas as cartas
    for(int i = 0; i < 16; i++)
    {
        //Mostra a letra caso a carta esteja certa
        if(reveladas[i] || cartas[i].encontrada)
            cout << cartas[i].simbolo << "\t";
        else
        // Caso erre mostra o número da posição
            cout << i + 1 << "\t";
        // Quebra a linha a cada 4 cartas
        if((i + 1) % 4 == 0)
            cout << endl;
    }

    cout << endl;
}
//Conta quantas cartas já foram encontradas do jogo
int contarEncontradas(vector<Carta>& cartas, int indice)
{
    if(indice == cartas.size())
        return 0;

//Se a carta foi encontrada soma 1
    if(cartas[indice].encontrada)
        return 1 + contarEncontradas(cartas, indice + 1);

//Continua verificando as cartas        
    return contarEncontradas(cartas, indice + 1);
}
    //Salva o jogador no arquivo ranking.txt
void salvarRanking(string nome, int pontos)
{
    ofstream arquivo("ranking.txt", ios::app);

    arquivo << nome << " "
            << pontos << endl;

    arquivo.close();
}

void jogar() {
    std::string nome;
    cout << "Digite seu nome: ";
    cin >> nome;

{
//pares de cartas
    vector<char> simbolos =
    {
        'A','A',
        'B','B',
        'C','C',
        'D','D',
        'E','E',
        'F','F',
        'G','G',
        'H','H'
    };

//Embaralha as cartas
    random_device rd;
    mt19937 g(rd());

//Embaralha a posição das cartas
    shuffle(simbolos.begin(), simbolos.end(), g);

    vector<Carta> cartas;

    for(char letra : simbolos)
    {
        Carta c;

        c.simbolo = letra;
        c.encontrada = false;

        cartas.push_back(c);
    }

    int tentativas = 0;
    int erros = 0;

    while(true)
    {
        vector<bool> reveladas(16, false);

        exibirTabuleiro(cartas, reveladas);

        int p1, p2;

        cout << "Primeira carta (1-16): ";
        cin >> p1;

        cout << "Segunda carta (1-16): ";
        cin >> p2;

        p1--;
        p2--;

//Vai verificar se as posições são válidas
        if(p1 < 0 || p1 > 15 ||
           p2 < 0 || p2 > 15)
        {
            cout << "\nPosicao invalida!\n";

            this_thread::sleep_for(
                chrono::seconds(2));

            limparTela();
            continue;
        }

        if(p1 == p2)
        {
            cout << "\nEscolha cartas diferentes!\n";

            this_thread::sleep_for(
                chrono::seconds(5));

            limparTela();
            continue;
        }

        reveladas[p1] = true;
        reveladas[p2] = true;

        limparTela();

        exibirTabuleiro(cartas, reveladas);

        tentativas++;

        if(cartas[p1].simbolo ==
           cartas[p2].simbolo)
        {
            cout << "\nPAR ENCONTRADO!\n";

            cartas[p1].encontrada = true;
            cartas[p2].encontrada = true;
        }
        else
        {
            cout << "\nVOCE ERROU!\n";
            erros++; //soma um erro
        }

        this_thread::sleep_for(
            chrono::seconds(4));

        limparTela();

        if(contarEncontradas(cartas, 0) == 16)
        {
            cout << "================================\n";
            cout << "        VOCE VENCEU!\n";
            cout << "================================\n\n";

            int pontos = 80 - erros;

            if(pontos < 0)
            {
            pontos = 0;
            }

            cout << "Tentativas: " << tentativas << endl;
            cout << "Erros: " << erros << endl;
            cout << "Pontuacao: " << pontos << endl;
            cout << "Parabéns, " << nome << "!\n";
            cout << "================================\n\n";

            salvarRanking(nome, pontos);
            break;
            }
        }
    }
}

// Mostra o ranking dos jogadores
        void mostrarRanking()
        {
         vector<Jogador> ranking;

         ifstream arquivo("ranking.txt");

         Jogador jogador;

        while(arquivo >> jogador.nome >> jogador.pontos)
        {
            ranking.push_back(jogador);
        }

         arquivo.close();

         sort(ranking.begin(), ranking.end(),
         [](Jogador a, Jogador b)
         {
             return a.pontos > b.pontos;
         });

         cout << "\n===== RANKING =====\n\n";

        for(int i = 0; i < ranking.size(); i++)
        {
        cout << i + 1 << " - "
             << ranking[i].nome
             << " : "
             << ranking[i].pontos
             << " pontos\n";
        }
}