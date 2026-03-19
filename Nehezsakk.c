#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#define BOARD_SIZE 8



// Function prototypes
bool isWhiteKingInCheck(char board[BOARD_SIZE][BOARD_SIZE]);
bool threatensWhiteKing(char board[BOARD_SIZE][BOARD_SIZE], int blackRank, int blackFile, int whiteKingRank, int whiteKingFile, char piece);
void parseFEN(char *fen, char board[8][8]);
void displayBoard(char board[8][8]);
bool isEmptySquare(char piece);
bool isWhitePiece(char piece);
bool isBlackPiece(char piece);
bool isBlackKing(char piece);
void generatePawnMoves(char board[BOARD_SIZE][BOARD_SIZE]);
void generateBishopMoves(char board[BOARD_SIZE][BOARD_SIZE]);
void generateRookMoves(char board[BOARD_SIZE][BOARD_SIZE]);
void generateKnightMoves(char board[BOARD_SIZE][BOARD_SIZE]);
void generateQueenMoves(char board[BOARD_SIZE][BOARD_SIZE]);
void generateKingMoves(char board[BOARD_SIZE][BOARD_SIZE]);


void parseFEN(char *fen, char board[8][8]) {
	// Implementation for parsing FEN
	int rank = 7, file = 0;

	for (int i = 0; fen[i] != '\0'; i++)
	{
		if (fen[i] == '/')
		{
			rank--;
			file = 0;
		}
		else if (fen[i] >= '1' && fen[i] <= '8')
		{
			int numEmpty = fen[i] - '0';
			for (int j = 0; j < numEmpty; j++)
			{
				board[rank][file++] = ' ';
			}
		}
		else
		{
			board[rank][file++] = fen[i];
		}
	}
}

void displayBoard(char board[8][8]) {
	// Implementation for displaying the chess board
	 for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                printf(". ");
            } else {
                printf("%c ", board[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to check if a square is empty
bool isEmptySquare(char piece) {
    return piece == ' ';
}

// Function to check if a square contains a white piece
bool isWhitePiece(char piece) {
    return piece >= 'A' && piece <= 'Z';
}

// Function to check if a square contains a black piece
bool isBlackPiece(char piece) {
    return piece >= 'a' && piece <= 'z';
}

// Function to check if a square contains the black king
bool isBlackKing(char piece) {
    return piece == 'k';
}

// Function to generate pawn moves in algebraic notation for the white side
void generatePawnMoves(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        for (int file = 0; file < BOARD_SIZE; file++) {
            if (board[rank][file] == 'P') {
                // Check for promotions on the 7th rank
                if (rank == 6) {
                    // Regular promotions
                    if (isEmptySquare(board[rank + 1][file])) {
                        // Simulate the move
                        char temp = board[rank + 1][file];
                        board[rank + 1][file] = board[rank][file];
                        board[rank][file] = ' ';

                        // Check if the move puts the king in check
                        if (!isWhiteKingInCheck(board)) {
                            printf("%c%dQ, %c%dR, %c%dN, %c%dB, ", 'a' + file, rank + 2, 'a' + file, rank + 2,
                                   'a' + file, rank + 2, 'a' + file, rank + 2);
                        }

                        // Undo the move
                        board[rank][file] = board[rank + 1][file];
                        board[rank + 1][file] = temp;
                    }

                    // Promotions by capturing diagonally
                    // Check for promotions by capturing diagonally
                        if (file - 1 >= 0 && isBlackPiece(board[rank + 1][file - 1]) && !isBlackKing(board[rank + 1][file - 1])) {
                            // Simulate the move
                            char temp = board[rank + 1][file - 1];
                            board[rank + 1][file - 1] = board[rank][file];
                            board[rank][file] = ' ';

                        // Check if the move puts the king in check
                        if (!isWhiteKingInCheck(board)) {
                            printf("%cx%c%dQ, %cx%c%dR, %cx%c%dN, %cx%c%dB, ", 'a' + file, 'a' + file - 1, rank + 2,
                                   'a' + file, 'a' + file - 1, rank + 2, 'a' + file, 'a' + file - 1, rank + 2,
                                   'a' + file, 'a' + file - 1, rank + 2);
                        }

                        // Undo the move
                        board[rank][file] = board[rank + 1][file - 1];
                        board[rank + 1][file - 1] = temp;
                    }
                    if (file + 1 < BOARD_SIZE && isBlackPiece(board[rank + 1][file + 1]) && !isBlackKing(board[rank + 1][file + 1])) {
                        // Simulate the move
                        char temp = board[rank + 1][file + 1];
                        board[rank + 1][file + 1] = board[rank][file];
                        board[rank][file] = ' ';

                        // Check if the move puts the king in check
                        if (!isWhiteKingInCheck(board)) {
                            printf("%cx%c%dQ, %cx%c%dR, %cx%c%dN, %cx%c%dB, ", 'a' + file, 'a' + file + 1, rank + 2,
                                   'a' + file, 'a' + file + 1, rank + 2, 'a' + file, 'a' + file + 1, rank + 2,
                                   'a' + file, 'a' + file + 1, rank + 2);
                        }

                        // Undo the move
                        board[rank][file] = board[rank + 1][file + 1];
                        board[rank + 1][file + 1] = temp;
                    }

                }
                // Check for two-step forward move from starting position
                else if (rank == 1 && rank + 2 < BOARD_SIZE && isEmptySquare(board[rank + 1][file]) && isEmptySquare(board[rank + 2][file])) {
                   // Simulate the move
                    char temp1 = board[rank + 1][file];
                    char temp2 = board[rank + 2][file];
                    board[rank + 1][file] = board[rank][file];
                    board[rank][file] = ' ';

                    // Check if the move puts the king in check
                    if (!isWhiteKingInCheck(board)) {
                        printf("%c%d, ", 'a' + file, rank + 3);
                    }

                    // Undo the move
                    board[rank][file] = board[rank + 1][file];
                    board[rank + 1][file] = temp1;
                    board[rank + 2][file] = temp2;
                    // Check for one-step forward move
                 if (rank + 1 < BOARD_SIZE && isEmptySquare(board[rank + 1][file])) {
                    // Simulate the move
                    char temp = board[rank + 1][file];
                    board[rank + 1][file] = board[rank][file];
                    board[rank][file] = ' ';

                    // Check if the move puts the king in check
                    if (!isWhiteKingInCheck(board)) {
                        printf("%c%d, ", 'a' + file, rank + 2);
                    }

                    // Undo the move
                    board[rank][file] = board[rank + 1][file];
                    board[rank + 1][file] = temp;

                }

                // Check for capturing diagonally
                else if (rank + 1 < BOARD_SIZE) {
                    if (file - 1 >= 0 && isBlackPiece(board[rank + 1][file - 1]) && !isBlackKing(board[rank + 1][file - 1])) {
                        // Simulate the move
                        char temp = board[rank + 1][file - 1];
                        board[rank + 1][file - 1] = board[rank][file];
                        board[rank][file] = ' ';

                        // Check if the move puts the king in check
                        if (!isWhiteKingInCheck(board)) {
                            printf("%cx%c%d, ", 'a' + file, 'a' + file - 1, rank + 2);
                        }

                        // Undo the move
                        board[rank][file] = board[rank + 1][file - 1];
                        board[rank + 1][file - 1] = temp;
                        }
                    if (file + 1 < BOARD_SIZE && isBlackPiece(board[rank + 1][file + 1]) && !isBlackKing(board[rank + 1][file + 1])) {
                        // Simulate the move
                        char temp = board[rank + 1][file + 1];
                        board[rank + 1][file + 1] = board[rank][file];
                        board[rank][file] = ' ';

                        // Check if the move puts the king in check
                        if (!isWhiteKingInCheck(board)) {
                            printf("%cx%c%d, ", 'a' + file, 'a' + file + 1, rank + 2);
                        }

                        // Undo the move
                        board[rank][file] = board[rank + 1][file + 1];
                        board[rank + 1][file + 1] = temp;
                        }
                    }
                }

                // Check for regular one-step forward move
                else if (rank + 1 < BOARD_SIZE && isEmptySquare(board[rank + 1][file])) {
                    // Simulate the move
                    char temp = board[rank + 1][file];
                    board[rank + 1][file] = board[rank][file];
                    board[rank][file] = ' ';

                    // Check if the move puts the king in check
                    if (!isWhiteKingInCheck(board)) {
                        printf("%c%d, ", 'a' + file, rank + 2);
                    }

                    // Undo the move
                    board[rank][file] = board[rank + 1][file];
                    board[rank + 1][file] = temp;

                }



                // Check for capturing diagonally
                else if (rank + 1 < BOARD_SIZE) {
                    if (file - 1 >= 0 && isBlackPiece(board[rank + 1][file - 1]) && !isBlackKing(board[rank + 1][file - 1])) {
                        // Simulate the move
                        char temp = board[rank + 1][file - 1];
                        board[rank + 1][file - 1] = board[rank][file];
                        board[rank][file] = ' ';

                        // Check if the move puts the king in check
                        if (!isWhiteKingInCheck(board)) {
                            printf("%cx%c%d, ", 'a' + file, 'a' + file - 1, rank + 2);
                        }

                        // Undo the move
                        board[rank][file] = board[rank + 1][file - 1];
                        board[rank + 1][file - 1] = temp;
                    }
                    if (file + 1 < BOARD_SIZE && isBlackPiece(board[rank + 1][file + 1]) && !isBlackKing(board[rank + 1][file + 1])) {
                        // Simulate the move
                        char temp = board[rank + 1][file + 1];
                        board[rank + 1][file + 1] = board[rank][file];
                        board[rank][file] = ' ';

                        // Check if the move puts the king in check
                        if (!isWhiteKingInCheck(board)) {
                            printf("%cx%c%d, ", 'a' + file, 'a' + file + 1, rank + 2);
                        }

                        // Undo the move
                        board[rank][file] = board[rank + 1][file + 1];
                        board[rank + 1][file + 1] = temp;
                    }
                }
            }
        }
    }
}

// Function to generate legal moves for the white bishops in algebraic notation
void generateBishopMoves(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        for (int file = 0; file < BOARD_SIZE; file++) {
            if (board[rank][file] == 'B') {
                // Generate moves in all directions
                for (int i = -1; i <= 1; i += 2) {
                    for (int j = -1; j <= 1; j += 2) {
                        int newRank = rank + i;
                        int newFile = file + j;

                        // Continue moving diagonally until out of bounds or a piece is encountered
                        while (newRank >= 0 && newRank < BOARD_SIZE && newFile >= 0 && newFile < BOARD_SIZE) {
                            // Simulate the move
                            char temp = board[newRank][newFile];
                            board[newRank][newFile] = board[rank][file];
                            board[rank][file] = ' ';

                            // Check if the move puts the king in check
                            if (!isWhiteKingInCheck(board)) {
                                if (isEmptySquare(temp)) {
                                    printf("B%c%d, ", 'a' + newFile, newRank + 1);
                                } else if (isBlackPiece(temp) && !isBlackKing(temp)) {
                                    printf("Bx%c%d, ", 'a' + newFile, newRank + 1);
                                }
                            }

                            // Undo the move
                            board[rank][file] = board[newRank][newFile];
                            board[newRank][newFile] = temp;

                            if (!isEmptySquare(board[newRank][newFile]) || isWhitePiece(board[newRank][newFile])) {
                                break; // Stop further moves in this direction if a piece is encountered
                            }

                            newRank += i;
                            newFile += j;
                        }
                    }
                }
            }
        }
    }
}

// Function to generate legal moves for the rook in algebraic notation
void generateRookMoves(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        for (int file = 0; file < BOARD_SIZE; file++) {
            if (board[rank][file] == 'R') {
                // Generate moves in all directions
                for (int i = -1; i <= 1; i++) {
                    for (int j = -1; j <= 1; j++) {
                        // Skip diagonal directions
                        if ((i == 0) != (j == 0)) {
                            int newRank = rank + i;
                            int newFile = file + j;

                            // Continue moving until out of bounds or a piece is encountered
                            while (newRank >= 0 && newRank < BOARD_SIZE && newFile >= 0 && newFile < BOARD_SIZE) {
                                if (isEmptySquare(board[newRank][newFile])) {
                                    // Simulate the move
                                    char temp = board[newRank][newFile];
                                    board[newRank][newFile] = board[rank][file];
                                    board[rank][file] = ' ';

                                    // Check if the move puts the king in check
                                    if (!isWhiteKingInCheck(board)) {
                                        printf("R%c%d, ", 'a' + newFile, newRank + 1);
                                    }

                                    // Undo the move
                                    board[rank][file] = board[newRank][newFile];
                                    board[newRank][newFile] = temp;
                                } else if (isBlackPiece(board[newRank][newFile]) && !isBlackKing(board[newRank][newFile])) {
                                    // Simulate the capture move
                                    char temp = board[newRank][newFile];
                                    board[newRank][newFile] = board[rank][file];
                                    board[rank][file] = ' ';

                                    // Check if the move puts the king in check
                                    if (!isWhiteKingInCheck(board)) {
                                        printf("Rx%c%d, ", 'a' + newFile, newRank + 1);
                                    }

                                    // Undo the move
                                    board[rank][file] = board[newRank][newFile];
                                    board[newRank][newFile] = temp;

                                    break; // Stop further moves in this direction if a capture is made
                                } else if (isWhitePiece(board[newRank][newFile])) {
                                    break; // Stop further moves in this direction if a white piece is encountered
                                }

                                newRank += i;
                                newFile += j;
                            }
                        }
                    }
                }
            }
        }
    }
}

// Function to generate legal moves for the knight in algebraic notation
void generateKnightMoves(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Possible knight moves (relative to the knight's position)
    int knightMoves[8][2] = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
                             {1, -2}, {1, 2}, {2, -1}, {2, 1}};

    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        for (int file = 0; file < BOARD_SIZE; file++) {
            if (board[rank][file] == 'N') {
                // Generate moves
                for (int i = 0; i < 8; i++) {
                    int newRank = rank + knightMoves[i][0];
                    int newFile = file + knightMoves[i][1];

                    // Check if the move is within the bounds
                    if (newRank >= 0 && newRank < BOARD_SIZE && newFile >= 0 && newFile < BOARD_SIZE) {
                        // Simulate the move
                        char temp = board[newRank][newFile];
                        board[newRank][newFile] = board[rank][file];
                        board[rank][file] = ' ';

                        // Check if the move puts the king in check
                        if (!isWhiteKingInCheck(board)) {
                            if (isEmptySquare(temp)) {
                                printf("N%c%d, ", 'a' + newFile, newRank + 1);
                            } else if (isBlackPiece(temp) && !isBlackKing(temp)) {
                                printf("Nx%c%d, ", 'a' + newFile, newRank + 1);
                            }
                        }

                        // Undo the move
                        board[rank][file] = board[newRank][newFile];
                        board[newRank][newFile] = temp;
                    }
                }
            }
        }
    }
}

// Function to generate legal moves for the queen in algebraic notation
void generateQueenMoves(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Possible queen moves (horizontal, vertical, and diagonal)
    int queenMoves[8][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        for (int file = 0; file < BOARD_SIZE; file++) {
            if (board[rank][file] == 'Q') {
                // Generate moves
                for (int i = 0; i < 8; i++) {
                    int newRank = rank + queenMoves[i][0];
                    int newFile = file + queenMoves[i][1];

                    // Continue moving until out of bounds or a piece is encountered
                    while (newRank >= 0 && newRank < BOARD_SIZE && newFile >= 0 && newFile < BOARD_SIZE) {
                        if (isEmptySquare(board[newRank][newFile])) {
                            // Simulate the move
                            char temp = board[newRank][newFile];
                            board[newRank][newFile] = board[rank][file];
                            board[rank][file] = ' ';

                            // Check if the move puts the king in check
                            if (!isWhiteKingInCheck(board)) {
                                printf("Q%c%d, ", 'a' + newFile, newRank + 1);
                            }

                            // Undo the move
                            board[rank][file] = board[newRank][newFile];
                            board[newRank][newFile] = temp;
                        } else if (isBlackPiece(board[newRank][newFile]) && !isBlackKing(board[newRank][newFile])) {
                            // Simulate the move
                            char temp = board[newRank][newFile];
                            board[newRank][newFile] = board[rank][file];
                            board[rank][file] = ' ';

                            // Check if the move puts the king in check
                            if (!isWhiteKingInCheck(board)) {
                                printf("Qx%c%d, ", 'a' + newFile, newRank + 1);
                            }

                            // Undo the move
                            board[rank][file] = board[newRank][newFile];
                            board[newRank][newFile] = temp;

                            break; // Stop further moves in this direction if a capture is made
                        } else if (isWhitePiece(board[newRank][newFile])) {
                            break; // Stop further moves in this direction if a white piece is encountered
                        }

                        newRank += queenMoves[i][0];
                        newFile += queenMoves[i][1];
                    }
                }
            }
        }
    }
}


// Function to generate moves for the white king in algebraic notation
void generateKingMoves(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        for (int file = 0; file < BOARD_SIZE; file++) {
            if (board[rank][file] == 'K') {
                // Generate moves
                for (int i = -1; i <= 1; i++) {
                    for (int j = -1; j <= 1; j++) {
                        if (i == 0 && j == 0) {
                            continue; // Skip the case where both i and j are 0 (no move)
                        }

                        int newRank = rank + i;
                        int newFile = file + j;

                        // Check if the move is within the bounds
                        if (newRank >= 0 && newRank < BOARD_SIZE && newFile >= 0 && newFile < BOARD_SIZE &&
                            (isEmptySquare(board[newRank][newFile]) || (isBlackPiece(board[newRank][newFile]) && !isBlackKing(board[newRank][newFile])))) {

                            // Simulate the move
                            char temp = board[newRank][newFile];
                            board[newRank][newFile] = board[rank][file];
                            board[rank][file] = ' ';

                            // Check if the move puts the king in check
                            if (!isWhiteKingInCheck(board)) {
                                if (isEmptySquare(temp)) {
                                    printf("K%c%d, ", 'a' + newFile, newRank + 1);
                                } else if (isBlackPiece(temp) && !isBlackKing(temp)) {
                                    printf("Kx%c%d, ", 'a' + newFile, newRank + 1);
                                }
                            }

                            // Undo the move
                            board[rank][file] = board[newRank][newFile];
                            board[newRank][newFile] = temp;
                        }
                    }
                }
            }
        }
    }
}

// Function to check if the white king is in check after a move is attempted
bool isWhiteKingInCheck(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Find the white king's position
    int kingRank = -1, kingFile = -1;
    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        for (int file = 0; file < BOARD_SIZE; file++) {
            if (board[rank][file] == 'K') {
                kingRank = rank;
                kingFile = file;
                break;
            }
        }
        if (kingRank != -1) {
            break;
        }
    }

    // Check if the king is in check
    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        for (int file = 0; file < BOARD_SIZE; file++) {
            if (isBlackPiece(board[rank][file]) && !isBlackKing(board[rank][file])) {
                char piece = board[rank][file];

                // Check if the black piece threatens the king based on its movement rules
                if (threatensWhiteKing(board, rank, file, kingRank, kingFile, piece)) {
                    return true;
                }
            }
        }
    }

    // The king is not in check
    return false;
}
// Function to check if a specific black piece threatens the white king
bool threatensWhiteKing(char board[BOARD_SIZE][BOARD_SIZE], int blackRank, int blackFile, int whiteKingRank, int whiteKingFile, char piece) {
    // Pawn threat
    if (piece == 'p' && blackRank + 1 < BOARD_SIZE) {
        if ((blackFile - 1 >= 0 && board[blackRank + 1][blackFile - 1] == 'K') ||
            (blackFile + 1 < BOARD_SIZE && board[blackRank + 1][blackFile + 1] == 'K')) {
            return true;
        }
    }

    // Knight threat
    if (piece == 'n') {
        int knightMoves[8][2] = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
                                 {1, -2}, {1, 2}, {2, -1}, {2, 1}};

        for (int i = 0; i < 8; i++) {
            int newRank = blackRank + knightMoves[i][0];
            int newFile = blackFile + knightMoves[i][1];

            if (newRank >= 0 && newRank < BOARD_SIZE && newFile >= 0 && newFile < BOARD_SIZE &&
                newRank == whiteKingRank && newFile == whiteKingFile) {
                return true;
            }
        }
    }

    // Bishop threat
    if (piece == 'b' || piece == 'q') {
        int rankDiff = abs(blackRank - whiteKingRank);
        int fileDiff = abs(blackFile - whiteKingFile);

        // Check for white pieces blocking the path
        int rankDirection = (blackRank < whiteKingRank) ? 1 : (blackRank > whiteKingRank) ? -1 : 0;
        int fileDirection = (blackFile < whiteKingFile) ? 1 : (blackFile > whiteKingFile) ? -1 : 0;

        int currentRank = blackRank + rankDirection;
        int currentFile = blackFile + fileDirection;

        while (currentRank != whiteKingRank || currentFile != whiteKingFile) {
            if (isWhitePiece(board[currentRank][currentFile])) {
                return false; // White piece blocks the path
            }

            currentRank += rankDirection;
            currentFile += fileDirection;
        }

        return true;
    }

    // Rook threat
    if (piece == 'r' || piece == 'q') {
        if (blackRank == whiteKingRank || blackFile == whiteKingFile) {
            // Check for white pieces blocking the path
            int rankDirection = (blackRank < whiteKingRank) ? 1 : (blackRank > whiteKingRank) ? -1 : 0;
            int fileDirection = (blackFile < whiteKingFile) ? 1 : (blackFile > whiteKingFile) ? -1 : 0;

            int currentRank = blackRank + rankDirection;
            int currentFile = blackFile + fileDirection;

            while (currentRank != whiteKingRank || currentFile != whiteKingFile) {
                if (isWhitePiece(board[currentRank][currentFile])) {
                    return false; // White piece blocks the path
                }

                currentRank += rankDirection;
                currentFile += fileDirection;
            }

            return true;
        }
    }

    // King threat
    if (piece == 'k') {
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                int newRank = blackRank + i;
                int newFile = blackFile + j;

                if (newRank >= 0 && newRank < BOARD_SIZE && newFile >= 0 && newFile < BOARD_SIZE &&
                    newRank == whiteKingRank && newFile == whiteKingFile) {
                    return true;
                }
            }
        }
    }

    return false;
}


int main() {
	char fen[100];
	printf("Enter FEN: ");
	scanf("%s", fen);

	char board[8][8];
	parseFEN(fen, board);
	displayBoard(board);
    generatePawnMoves(board);
    generateBishopMoves(board);
    generateRookMoves(board);
    generateKnightMoves(board);
    generateQueenMoves(board);
    generateKingMoves(board);
	return 0;
}
