// TicTacToe.h Includes Content of TicTacToe.h, Player.h, and Input.h
#include "TicTacToe.h"

int main() {
    // Player Information Setup
    Player player1st;
    Player player2nd;
    cout << "-- Setup for Player 01 --" << endl;
    player1st.set();
    currentSymbol = player1st.symbol;
    cout << "\n-- Setup for Player 02 --" << endl;
    do {
        player2nd.set();
        if (player2nd.symbol == currentSymbol) {
            cout << "\nERROR: Symbol \" " << currentSymbol << " \" is Used by Player 01!" << endl;
        }
    } while (player2nd.symbol == currentSymbol);

    // Game Setup
    Board currentBoard;
    currentBoard.reset(true);
    do {
        cout << endl;
        currentBoard.print();
        currentBoard.set(currentSymbol, rowID, columnID);
        curentMoves++;

        // Reset Game when Player Plays Again
        if (currentBoard.check(currentSymbol)) {
            cout << "\n-- \" " << currentSymbol << " \" wins! --" << endl;
            cout << endl;
            currentBoard.print();
            if (currentSymbol == player1st.symbol) {
                player1st.score++;
            }
            else {
                player2nd.score++;
            }
            player1st.info();
            player2nd.info();
            cout << "\n-- Let's Do Another Round? --" << endl;
            cout << "Press \" # \" to Continue: ";
            currentSymbol = get_symbol(currentSymbol);
            if (currentSymbol == '#') {
                curentMoves = 0;
                currentBoard.reset(true);
            }
            else {
                cout << "Thanks for Playing :D" << endl;
                break;
            }
        }

        // Reset Game If Result is a Draw.
        if (curentMoves >= currentBoard.totalMoves) {
            cout << "\n-- It's a Draw. Another Round! --" << endl;
            player1st.score++;
            player2nd.score++;
            player1st.info();
            player2nd.info();
            curentMoves = 0;
            currentBoard.reset(true);
        }

        // Switch Player Turn for Each Move
        // If Player 01 Finished a Move 
        // -> currentSymbol == player2nd.symbol
        // If Player 02 Finished a Move  
        // -> currentSymbol == player1st.symbol
        currentSymbol = (currentSymbol == player1st.symbol) ? player2nd.symbol : player1st.symbol;
    } while (curentMoves < currentBoard.totalMoves);
    return 0;
}
