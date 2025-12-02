#include <iostream>
#include <string>
#include <stdio.h>
using namespace std;

void clearMemory(int n,  int** board)
{
	for (int i = 0; i < n; i++)
	{
		delete[] board[i];
	}
	delete[] board;
}

int checkWin(int n, int m, int k, int** board)
{
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < m; j++)
			{
				if (j + 1 < m)
				{
					if (board[i][j] == board[i][j + 1] && board[i][j] != 0)
					{
						int l = 1;
						for (int s = 0; s < k-1; s++)
						{
							if (j + s + 1 < m)
							{
								if (board[i][j + s] == board[i][j + s + 1])
								{
									l++;
									if(l >= k)
									{
										if (board[i][j + s] == 1)
										{
											return 1;
										}
										else
										{
											return -1;
										}
									}
								}
							}
						}
					}
				}
				if (i + 1 < n)
				{
					if (board[i][j] == board[i + 1][j] && board[i][j] != 0)
					{
						int l = 1;
						for (int s = 0; s < k-1; s++)
						{
							if (i + s + 1 < n)
							{
								if (board[i + s][j] == board[i + s + 1][j])
								{
									l++;
									if (l >= k)
									{
										if (board[i+s][j] == 1)
										{
											return 1;
										}
										else
										{
											return -1;
										}
									}
								}
							}
						}
					}
				}
				if (i + 1 < n && j - 1 >= 0)
				{
					if (board[i][j] == board[i + 1][j - 1] && board[i][j] != 0)
					{
						int l = 1;
						for (int s = 0; s < k-1; s++)
						{
							if (i + s + 1 < n && j - s - 1 >= 0)
							{
								if (board[i + s][j - s] == board[i + s + 1][j - s - 1])
								{
									l++;
									if (l >= k)
									{
										if (board[i+s][j - s] == 1)
										{
											return 1;
										}
										else
										{
											return -1;
										}
									}
								}
							}
						}
					}
				}
				if (i + 1 < n && j + 1 < m)
				{
					if (board[i][j] == board[i + 1][j + 1] && board[i][j] != 0)
					{
						int l = 1;
						for (int s = 0; s < k - 1; s++)
						{
							if (i + s + 1 < n && j + s + 1 < m)
							{
								if (board[i + s][j + s] == board[i + s + 1][j + s + 1])
								{
									l++;
									if (l >= k)
									{
										if (board[i+s][j + s] == 1)
										{
											return 1;
										}
										else
										{
											return -1;
										}
									}
								}
							}
						}
					}
				}
			}
		}
	return 0;
}

void genAllPosMov(int n, int m, int k, int player, int** board)
{
	int count = 0;
	if (checkWin(n, m, k, board))
	{
		cout << "0" << "\n";
		return;
	};
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (board[i][j] == 0)
			{
				count++;
			}
		}
	}
	cout << count << "\n";
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < m; j++)
			{
				if (board[i][j] == 0)
				{
					for (int t = 0; t < n; t++)
					{
						for (int s = 0; s < m; s++)
						{
							if (t == i && s == j)
							{
								cout << player << " ";
							}
							else
							{
								cout << board[t][s] << " ";
							}
						}
						cout << "\n";
					}

				}
			}
		}
}

void genAllPosMovCutIfGameOver(int n, int m, int k, int player, int** board)
{
	int count = 0;
	if (checkWin(n, m, k, board))
	{
		cout << "0" << "\n";
		return;
	};
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (board[i][j] == 0)
			{
				count++;
			}
		}
	}
	int** board2 = new int* [n];
	for (int i = 0; i < n; i++)
	{
		board2[i] = new int[m];
	}
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (board[i][j] == 0)
			{
				for (int t = 0; t < n; t++)
				{
					for (int s = 0; s < m; s++)
					{
						if (t == i && s == j)
						{
							board2[t][s] = player;
						}
						else
						{
							board2[t][s] = board[t][s];
						}
					}
				}
				if (checkWin(n, m, k, board2))
				{
					cout << 1 << "\n";
					for (int t = 0; t < n; t++)
					{
						for (int s = 0; s < m; s++)
						{
							cout << board2[t][s] << " ";
						}
						cout << "\n";
					}
					clearMemory(n, board2);
					return;
				}
			}
		}
	}
	genAllPosMov(n, m, k, player, board);
}

int MiniMax(int n, int m, int k, int** board, int player)
{
	int score = checkWin(n, m, k, board);
	return 0;
}


void solveGameState(int n, int m, int k, int player, int** board)
{

}

void commandInterpreter(string command)
{
	if (command == "GEN_ALL_POS_MOV")
	{
		int n, m, k, player;
		cin >> n >> m >> k >> player;
		int** board = new int*[n];
		for (int i = 0; i < n; i++)
		{
			board[i] = new int[m];
		}
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < m; j++)
			{
				cin >> board[i][j];
			}
		}
		genAllPosMov(n, m, k, player, board);
		clearMemory(n, board);
	}
	else if (command == "GEN_ALL_POS_MOV_CUT_IF_GAME_OVER")
	{
		int n, m, k, player;
		cin >> n >> m >> k >> player;
		int** board = new int* [n];
		for (int i = 0; i < n; i++)
		{
			board[i] = new int[m];
		}
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < m; j++)
			{
				cin >> board[i][j];
			}
		}
		genAllPosMovCutIfGameOver(n, m, k, player, board);
	}
	else if (command == "SOLVE_GAME_STATE")
	{
		int n, m, k, player;
		cin >> n >> m >> k >> player;
		int** board = new int* [n];
		for (int i = 0; i < n; i++)
		{
			board[i] = new int[m];
		}
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < m; j++)
			{
				cin >> board[i][j];
			}
		}
		solveGameState(n, m, k, player, board);
	}
}

int main()
{
	ios_base::sync_with_stdio(0);
	char command[100];
	while (true) {
		scanf_s("%s", command, 100);
		if (feof(stdin) != 0)
			break;
		commandInterpreter(command);
	}
	return 0;
}