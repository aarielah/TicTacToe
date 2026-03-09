//
//  main.cpp
//  TicTacToeBoard
//
//  Created by Arielah Arana on 11/30/23.
//

#ifndef SMALL_BOARD
#define SMALL_BOARD

#include <iostream>
#include <iomanip>




class SmallBoard {
public:
      static const char BLANK = '-';
      static const char EX = 'X';
      static const char OH = 'O';
      static const int NUM_SQUARES = 9;

private:
      int numFilled;
      char squares[NUM_SQUARES];
      const int winSets[8][3] = { {0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6} };


public:
      int getNumFilled() const {
           // FILL IN done
          return numFilled;
      }
      int getNumBlanks() const {
           // FILL IN done
          return NUM_SQUARES - numFilled;
      }


      SmallBoard()
      {
                // FILL IN done
          numFilled = 0;
          for (int i = 0; i < NUM_SQUARES; ++i) {
                      squares[i] = BLANK;
                  }
      }

      bool inBounds(int squareNum) const {
                // FILL IN done
          return squareNum >= 0 && squareNum < NUM_SQUARES;
      }
    
     
    
   
   
      bool move(int squareNum) {
           // FILL IN done
          if (inBounds(squareNum) && isBlank(squareNum)) {
                      squares[squareNum] = isXTurn() ? EX : OH;
                      ++numFilled;
                      return true;
                  }
            return false;
      }

      bool unMove(int squareNum) {
          // FILL IN done
          if (inBounds(squareNum) && !isBlank(squareNum)) {
                      squares[squareNum] = BLANK;
                      --numFilled;
                      return true;
                  }
                  return false;
      }
    bool isBlank(int squareNum) const  {
          return squares[squareNum] == BLANK;
    }

      bool isTaken(int squareNum) const {
             // FILL IN done
          return !isBlank(squareNum);
      }
   

      bool isX(int squareNum) const  {
              // FILL IN done
          return squares[squareNum] == EX;
      }

      bool isO(int squareNum) const {
                // FILL IN done
          return squares[squareNum] == OH;
      }
    bool isXTurn() const {
        return numFilled % 2 == 0;
  }
    bool isOTurn() const {
        return numFilled % 2 == 1;
  }


      int getBoardValue() const {
             // FILL IN done
          int xWins = 0, oWins = 0;

             for (int i = 0; i < 8; i++) {
                 int countX = 0, countO = 0;
                 
                 for (int j = 0; j < 3; j++) {
                     int square = winSets[i][j];
                     if (isX(square)) {
                         ++countX;
                     } else if (isO(square)) {
                         ++countO;
                     }
                 }

                
                 if (countX == 3) {
                     ++xWins;
                 }

                 
                 if (countO == 3) {
                     ++oWins;
                 }
             }

             return xWins - oWins;
      }

      // specialized for a 3 by 3 board.
      void printBoard(bool includeNumbers = true) const {
            std::cout << std::endl;
            for (int i = 0; i < 3; i++) {
                  for (int j = 0; j < 3; j++) {
                        char ch = squares[i * 3 + j];
                        std::cout << std::setw(7);
                        std::cout << ch;
                  }
                  std::cout << "\t\t";
                  if (includeNumbers)
                        for (int j = 0; j < 3; j++) {
                              std::cout << std::setw(7);
                              std::cout << i * 3 + j;
                        }
                  std::cout << std::endl << std::endl << std::endl;
            }
            std::cout << std::endl << std::endl;
      }

};

int main() {
        SmallBoard board;

        board.printBoard();
        std::cout << "Number of filled squares: " << board.getNumFilled() << std::endl;
        std::cout << "Number of blank squares: " << board.getNumBlanks() << std::endl;

        std::cout << "Making a move at square 4..." << std::endl;
        board.move(4);
        board.printBoard();

        std::cout << "Is square 4 taken? " << (board.isTaken(4) ? "Yes" : "No") << std::endl;
        std::cout << "Is square 4 an X? " << (board.isX(4) ? "Yes" : "No") << std::endl;

        std::cout << "Undoing the last move..." << std::endl;
        board.unMove(4);
        board.printBoard();

        std::cout << "Is it X's turn? " << (board.isXTurn() ? "Yes" : "No") << std::endl;

        std::cout << "Board Value: " << board.getBoardValue() << std::endl;

        return 0;
}

#endif
