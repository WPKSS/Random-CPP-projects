#include <iostream>
using namespace std;

struct State {
	int size;
	int redPawn, bluePawn;
	bool correct;
	int gameOver;
	bool possible;
};

void clearMem(int** board, int size)
{
	for (int i = 0; i < size; i++)
	{
		delete[] board[i];
	}
	delete[] board;
}

void readBoard(State* boardState, char board[][70])
{
	int i = 0;
	int j = 0;
	std::cin >> std::noskipws;
	do {
		while (1)
		{
			char t;
			cin >> t;
			if (t == ' ')
			{
				continue;
			}
			else if (t == '\n')
			{
				board[i][j] = '\0';
				break;
			}
			else if (t == 'b')
			{
				boardState->bluePawn++;
			}
			else if (t == 'r')
			{
				boardState->redPawn++;
			}
			board[i][j] = t;
			j++;
		}
		i++;
		j = 0;
	} while (strcmp(board[i-1], "---") || i-1 == 0);
	cin >> skipws;
	boardState->size = (i - 1) / 2;
	return;
}

void createHex(int** hexBoard, char board[][70], int hexSize)
{
	int boardSize = (hexSize + 1) / 2;
	int j = 0;
	for (int i = boardSize; i > (-boardSize); i--)
	{
		int xPos = boardSize - i;
		int k = 0;
		do {
			if (board[xPos][k] == '<')
			{
				if (board[xPos][k + 1] == '>')
				{
					hexBoard[xPos-1][abs(i) + j] = 5;
					j += 2;
				}
				else
				{
					hexBoard[xPos-1][abs(i) + j] = (board[xPos][k + 1] == 'r' ? 1 : 2);
					j += 2;
				}
			}
			k++;
		} while (board[xPos][k] != '\0');
		j = 0;
	}
}

void isCorrect(State* boardState)
{
	int diff = boardState->redPawn - boardState->bluePawn;
	if (diff == 1 || diff == 0)
	{
		boardState->correct = true;
	}
	return;
}

bool checkBounds(int i, int j, int boardSize)
{
	if (i >= 0 && i < boardSize * 2 - 1)
	{
		if (i <= boardSize - 1)
		{
			if (j >= boardSize - 1 - i && j <= boardSize - 1 + i)
			{
				return true;
			}
		}
		else if (i < boardSize * 2 - 1)
		{
			if (j >= i - boardSize - 1 && j <= boardSize*2 - (i - (boardSize - 1)))
			{
				return true;
			}
		}
	}
	return false;
}

void searchWin(int** hexBoard, int i, int j, int player, int boardSize, State* boardState)
{
	int hexSize = boardSize * 2 - 1;
	/*if (boardState->gameOver != 0)
	{
		return;
	}*/
	hexBoard[i][j] += 2;
	/*for (int i = 0; i < hexSize; i++)
	{
		for (int j = 0; j < hexSize; j++)
		{
			if (hexBoard[i][j] != 5 && hexBoard[i][j] != 1 && hexBoard[i][j] != 2 && hexBoard[i][j] != 3 && hexBoard[i][j] != 4)
			{
				cout << "X" << " ";
				continue;
			}
			cout << hexBoard[i][j] << " ";
		}
		cout << "\n";
	}
	cout << "\n";*/
	if (player == 1)
	{
		if (j == (boardSize - 1) * 2 - (i - (boardSize - 1)))
		{
			boardState->gameOver = 1;
			return;
		}
		//cout << i << " " << j << " " << hexBoard[i][j] << "\n";
	}
	else if (player == 2)
	{
		if (j == i - (boardSize - 1))
		{
			boardState->gameOver = 2;
			return;
		}
	}
	if (checkBounds(i + 1, j - 1, boardSize))
	{
		if (hexBoard[i + 1][j - 1] == player)
		{
			if (boardState->gameOver != 0)
			{
				boardState->possible = false;
			}
			searchWin(hexBoard, i + 1, j - 1, player, boardSize, boardState);
		}
	}
	if (checkBounds(i + 1, j + 1, boardSize))
	{
		if (hexBoard[i + 1][j + 1] == player)
		{
			if (boardState->gameOver != 0)
			{
				boardState->possible = false;
			}
			searchWin(hexBoard, i + 1, j + 1, player, boardSize, boardState);
		}
	}
	if (checkBounds(i + 2, j, boardSize))
	{
		if (hexBoard[i + 2][j] == player)
		{
			if (boardState->gameOver != 0)
			{
				boardState->possible = false;
			}
			searchWin(hexBoard, i + 2, j, player, boardSize, boardState);
		}
	}
	if (checkBounds(i - 1, j - 1, boardSize))
	{
		if (hexBoard[i - 1][j - 1] == player)
		{
			if (boardState->gameOver != 0)
			{
				boardState->possible = false;
			}
			searchWin(hexBoard, i - 1, j - 1, player, boardSize, boardState);
		}
	}
	if (checkBounds(i - 1, j + 1, boardSize))
	{
		if (hexBoard[i - 1][j + 1] == player)
		{
			if (boardState->gameOver != 0)
			{
				boardState->possible = false;
			}
			searchWin(hexBoard, i - 1, j + 1, player, boardSize, boardState);
		}
	}
	if (checkBounds(i - 2, j, boardSize))
	{
		if (hexBoard[i - 2][j] == player)
		{
			if (boardState->gameOver != 0)
			{
				boardState->possible = false;
			}
			searchWin(hexBoard, i - 2, j, player, boardSize, boardState);
		}
	}
	return;
}

void resetBoard(int** hexBoard, int hexSize)
{
	for (int i = 0; i < hexSize; i++)
	{
		for (int j = 0; j < hexSize; j++)
		{
			if (hexBoard[i][j] == 4 || hexBoard[i][j] == 3)
			{
				hexBoard[i][j] -= 2;
			}
		}
	}
}

void isGameOver(State* boardState, int** hexBoard)
{
	int hexSize = boardState->size * 2 - 1;
	if (boardState->correct == false)
	{
		return;
	}
	int count = 0;
	boardState->possible = true;
	for (int i = 0; i < boardState->size; i++)
	{
		if (hexBoard[i][(boardState->size - 1) - i] == 1)
		{
			searchWin(hexBoard, i, (boardState->size - 1) - i, 1, boardState->size, boardState);
		}
	}
		/*if (boardState->gameOver != 0) {
			count++;
			boardState->gameOver = 0;
			//break;
		}
		if (count > 1)
		{
			boardState->gameOver = 1;
			return;
		}
		
	}
	if (count == 1)
	{
		boardState->gameOver = 1;
		count = 0;
	}*/
	/*for (int i = 0; i < hexSize; i++)
	{
		for (int j = 0; j < hexSize; j++)
		{
			if (hexBoard[i][j] != 5 && hexBoard[i][j] != 1 && hexBoard[i][j] != 2 && hexBoard[i][j] != 3 && hexBoard[i][j] != 4)
			{
				cout << "X" << " ";
				continue;
			}
			cout << hexBoard[i][j] << " ";
		}
		cout << "\n";
	}
	cout << "\n";*/
	//int win = boardState->gameOver;
	//boardState->gameOver = 0;
	if (boardState->gameOver == 0)
	{
		for (int i = 0; i < boardState->size; i++)
		{
			if (hexBoard[i][(boardState->size - 1) + i] == 2)
			{
				searchWin(hexBoard, i, (boardState->size - 1) + i, 2, boardState->size, boardState);
			}
		}
	}
		/*if (boardState->gameOver != 0) {
			count++;
			boardState->gameOver = 0;
			//break;
		}
		if (count > 1)
		{
			boardState->gameOver = 2;
			return;
		}
	}
	if (count == 1)
	{
		boardState->gameOver = 2;
		count = 0;
	}*/
//	cout << count;
	/*int diff = boardState->redPawn - boardState->bluePawn;
	if (diff == 0 && win == 0 && boardState->gameOver == 2)
	{
		boardState->possible = true;
	}
	else if ((diff == 1 || diff == 0) && boardState->gameOver == 0 && win == 1)
	{
		boardState->possible = true;
		boardState->gameOver = win;
	}
	else if ((diff == 1 || diff == 0) && win == 0 && boardState->gameOver == 0)
	{
		boardState->possible = true;
	}*/
}

void analyzeBoard(State* boardState, char board[][70])
{
	int hexSize = boardState->size * 2 - 1;
	int** hexBoard = new int* [hexSize];
	for (int i = 0; i < hexSize; i++)
	{
		hexBoard[i] = new int[hexSize];
	}
	createHex(hexBoard, board, hexSize);
	/*for (int i = 0; i < hexSize; i++)
	{
		for (int j = 0; j < hexSize; j++)
		{
			if (hexBoard[i][j] != 5 && hexBoard[i][j] != 1 && hexBoard[i][j] != 2)
			{
				cout << 0 << " ";
				continue;
			}
			cout << hexBoard[i][j] << " ";
		}
		cout << "\n";
	}
	cout << "\n";*/
	isCorrect(boardState);
	if (boardState->correct == true)
	{
		isGameOver(boardState, hexBoard);
		resetBoard(hexBoard, hexSize);
	}
	/*for (int i = 0; i < hexSize; i++)
	{
		for (int j = 0; j < hexSize; j++)
		{
			if (hexBoard[i][j] != 5 && hexBoard[i][j] != 1 && hexBoard[i][j] != 2 && hexBoard[i][j] != 3)
			{
				cout << 0 << " ";
				continue;
			}
			cout << hexBoard[i][j] << " ";
		}
		cout << "\n";
	}*/
	clearMem(hexBoard, hexSize);
}

void commandInterpreter(State boardState, char board[][70])
{
	while (cin)
	{
		char c = cin.get();
		if (c == ' ' || c == '\n')
		{
			continue;
		}
		if (c == '-')
		{
			cin.unget();
			return;
		}
		cin.unget();
		char command[100];
		cin >> command;
		if (!strcmp(command, "BOARD_SIZE"))
		{
			cout << boardState.size << "\n";
		}
		else if (!strcmp(command, "PAWNS_NUMBER"))
		{
			cout << boardState.redPawn + boardState.bluePawn << "\n";
		}
		else if (!strcmp(command, "IS_BOARD_CORRECT"))
		{
			cout << (boardState.correct ? "YES" : "NO") << "\n";
		}
		else if (!strcmp(command, "IS_GAME_OVER"))
		{
			if (boardState.correct == false)
			{
				cout << "NO\n\n";
			}
			else
			{
				if (boardState.gameOver != 0)
				{
					cout << (boardState.gameOver == 1 ? "YES RED" : "YES BLUE") << "\n\n";
				}
				else
				{
					cout << "NO\n\n";
				}
			}
		}
		else if (!strcmp(command, "IS_BOARD_POSSIBLE"))
		{
			if (boardState.correct == false)
			{
				cout << "NO\n\n";
			}
			else
			{
				cout << (boardState.possible == 1 ? "YES" : "NO") << "\n\n";
			}
		}
	}
}

int main()
{
	int i = 0;
	while (cin)
	{
		State boardState = { 0 };
		char board[30][70] = {};
		readBoard(&boardState, board);
		analyzeBoard(&boardState, board);
		commandInterpreter(boardState, board);
	}
	return 0;
}