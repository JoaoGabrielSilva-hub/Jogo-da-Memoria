#include <iostream>
#include "jogo.h"
using namespace std;

int main()
{
    char opcao;

//Menu
    do
    {
        cout << "=====================================\n";
        cout << "     BEM-VINDO AO JOGO DA MEMORIA\n";
        cout << "=====================================\n\n";

        cout << "1 - Jogar\n";
        cout << "2 - Ranking\n"; 
        cout << "3 - Sair\n\n";

        cout << "Escolha: ";
        cin >> opcao;

//Switch case para as opções do menu
        switch(opcao)
{
    case '1':
        jogar();
        break;

    case '2':
        mostrarRanking();
        break;

    case '3':
        cout << "\nEncerrando...\n";
        break;

    default:
        cout << "\nOpcao invalida!\n";
    
}
    } while(opcao != '3');

    return 0;
}