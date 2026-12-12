// Player.h Includes Content of Input.h"
#include "Player.h"

// Global Variables
char currentSymbol;
int curentMoves = 0,
    rowID = 0,
    columnID = 0;

// Structure of Board
struct Board {
    const static int scale = 5;
    const int totalMoves = scale * scale;
    char grid[scale][scale];
    void reset(bool restart);
    void set(char symbol, int rowID, int columnID);
    void print();
    bool check(char symbol);
};

// All Cell Values Reset to Hashtag
void Board::reset(bool restart) {
    if (restart) {
        for (int r = 0; r < scale; r++) {
            for (int c = 0; c < scale; c++) {
                grid[r][c] = '#';
            }
        }
    }
};

// Set a Symbol Inside the Board.grid
// Check If Cell Location is Out of Range or Occupied
void Board::set(char symbol, int rowID, int columnID) {
    cout << "-- \" " << symbol << " \" Turn --" << endl;
    cout << "HINT: Pick a cell location to make a move!" << endl;
    cout << "Example: To find cell [1][1]" << endl;
    cout << "      1. Type \"1\" to find row index" << endl;
    cout << "      2. Type whitespace and \"1\" to find column\n" << endl;

    bool rowRange = false,
        columnRange = false,
        occupied = false;
    do {
        cout << "Pick a row index (Index From 1 to " << scale << "): ";
        rowID = get_int(rowID, input);
        cout << "Pick a column index (From 1 to " << scale << "): ";
        columnID = get_int(columnID, input);

        // Adjust User Inputs to Find Actual Cell Location in Board.grid
        // Example: When rowID = 1 & columnID = 1
        //       -> Actual Cell Location to Find is [0][0]
        rowID -= 1;
        columnID -= 1;

        // Check If in Range of Row Index and Column Index
        rowRange = rowID < scale && rowID >= 0,
        columnRange = columnID < scale && columnID >= 0;
        if (rowRange && columnRange) {
            occupied = grid[rowID][columnID] != '#';
        }

        // Check If Player Find a Valid Cell
        if (!(rowRange && columnRange)) {
            cout << "\nERROR: Cell [" << rowID + 1 << "][" << columnID + 1 << "] is not found!" << endl;
        }
        else if (occupied) {
            cout << "\nERROR: Cell [" << rowID + 1 << "][" << columnID + 1 << "] is occupied!" << endl;
        }
        else {
            grid[rowID][columnID] = symbol;
        }
    } while (!(rowRange && columnRange) || occupied);
};

// Print Board Interface
void Board::print() {
    for (int r = 0; r < scale; r++) {
        for (int c = 0; c < scale; c++) {
            cout << grid[r][c] << "\t";
        }
        cout << "\n\n" << endl;
    }
};

// Check Win Conditions
bool Board::check(char symbol) {
    const int winLength = scale - 1;
    int horizontalStreak = 0,
        verticalStreak = 0,
        diagonalStreak = 0;

    // Horizontal: Go Across Each Row 
    for (int r = 0; r < scale; r++) {
        // If Previous Row fails to reach winLength: 
        // -> horizontalStreak = 0
        // -> Move to Next Row
        horizontalStreak = 0;

        for (int c = 0; c < scale; c++) {
            if (grid[r][c] == symbol) horizontalStreak++;
            // Streak in Current Row is Broken
            else horizontalStreak = 0;
            if (horizontalStreak == winLength) return true;
        }
    }

    // Vertical: Go Down Each Column
    for (int c = 0; c < scale; c++) {
        // If Previous Column fails to reach winLength:
        // -> verticalStreak = 0
        // -> Move to Next Column
        verticalStreak = 0;

        for (int r = 0; r < scale; r++) {
            if (grid[r][c] == symbol) verticalStreak++;
            // Streak in Current Column is Broken
            else verticalStreak = 0;
            if (verticalStreak == winLength) return true;
        }
    }

    // Diagonal " \ ": Start from Top Row or Left Column
    for (int startR = 0; startR < scale; startR++) {
        for (int startC = 0; startC < scale; startC++) {
            // Skip Any Cell That Start with:
            // Row Index = 0 or Column Index = 0
            if (startR != 0 && startC != 0) continue;

            // If Previous Diagonal " \ " fails to reach winLength: 
            // -> DiagonalStreak = 0
            // -> Move to Next Diagonal " \ "
            diagonalStreak = 0;

            // Check Cell Location based on startR and startC
            for (int r = startR, c = startC; r < scale && c < scale; r++, c++) {
                if (grid[r][c] == symbol) diagonalStreak++;
                // Streak in Current Diagonal " \ " is Broken
                else diagonalStreak = 0;
                if (diagonalStreak == winLength) return true;
            }
        }
    }

    // Diagonal " / ": Start from Top Row or Right Column 
    for (int startR = 0; startR < scale; startR++) {
        for (int startC = 0; startC < scale; startC++) {
            // Skip Any Cell That Start with:
            // Row Index = 0 or Column Index = 0
            if (startR != 0 && startC != scale - 1) continue;

            // If Previous Diagonal " / " fails to reach winLength:
            // -> DiagonalStreak = 0 
            // -> Move to Next Diagonal " / "
            diagonalStreak = 0;

            // Check Cell Location based on startR and startC
            for (int r = startR, c = startC; r < scale && c >= 0; r++, c--) {
                if (grid[r][c] == symbol) diagonalStreak++;
                // Streak in Current Diagonal " / " is Broken
                else diagonalStreak = 0;
                if (diagonalStreak == winLength) return true;
            }
        }
    }
    return false;
}
