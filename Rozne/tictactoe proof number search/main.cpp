#include <iostream>
#include <string>
#include <stdio.h>
#define INF 2147483647
// #define MIN_INF -2147483648
using namespace std;

template <typename T> class vectorClass {

	T* arr;
	int capacity;
	int current;

public:
	vectorClass()
	{
		arr = new T[1];
		capacity = 1;
		current = 0;
	}
	~vectorClass()
	{
		delete[] arr;
	}
	void push(T data)
	{
		if (current == capacity) {
			T* temp = new T[2 * capacity];
			for (int i = 0; i < capacity; i++) {
				temp[i] = arr[i];
			}
			delete[] arr;
			capacity *= 2;
			arr = temp;
		}
		arr[current] = data;
		current++;
	}
	void push(T data, int index)
	{
		if (index == capacity)
			push(data);
		else
			arr[index] = data;
	}
	T get(int index)
	{
		if (index < current)
			return arr[index];
		return NULL;
	}
};

struct node {
	vectorClass <node*> children;
	struct node* parent = NULL;
	int value = -1;
	char x = -1; char y = -1;
	int childAmount = 0;
	int proof = -1, disproof = -1;
	bool expanded = false;
	int type = 0; //0 - OR; 1 - AND
};

void clearMemory(int n, int** board)
{
	for (int i = 0; i < n; i++)
	{
		delete[] board[i];
	}
	delete[] board;
}

int checkWin(int n, int m, int k, int** board)
{
	int count = 0;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (board[i][j] == 0)
			{
				count++;
			}
			if (j + 1 < m)
			{
				if (board[i][j] == board[i][j + 1] && board[i][j] != 0)
				{
					int l = 1;
					for (int s = 0; s < k - 1; s++)
					{
						if (j + s + 1 < m)
						{
							if (board[i][j + s] == board[i][j + s + 1])
							{
								l++;
								if (l >= k)
								{
									if (board[i][j + s] == 1)
									{
										return 30;
									}
									else
									{
										return -30;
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
					for (int s = 0; s < k - 1; s++)
					{
						if (i + s + 1 < n)
						{
							if (board[i + s][j] == board[i + s + 1][j])
							{
								l++;
								if (l >= k)
								{
									if (board[i + s][j] == 1)
									{
										return 30;
									}
									else
									{
										return -30;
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
					for (int s = 0; s < k - 1; s++)
					{
						if (i + s + 1 < n && j - s - 1 >= 0)
						{
							if (board[i + s][j - s] == board[i + s + 1][j - s - 1])
							{
								l++;
								if (l >= k)
								{
									if (board[i + s][j - s] == 1)
									{
										return 30;
									}
									else
									{
										return -30;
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
									if (board[i + s][j + s] == 1)
									{
										return 30; //win 1
									}
									else
									{
										return -30; // win 2
									}
								}
							}
						}
					}
				}
			}
		}
	}
	if (count == 0)
	{
		return 4; //tie
	}
	return 0; //no one won, game ongoing
}

void setProof(node* node)
{
	if (node->expanded == true)
	{
		if (node->type == 1)//AND
		{
			node->proof = 0;
			node->disproof = INF;
			for (int i = 0; i < node->childAmount; i++) {
				node->proof = node->proof + node->children.get(i)->proof;
				if (node->children.get(i)->disproof < node->disproof)
					node->disproof = node->children.get(i)->disproof;
			}
		}
		else//OR
		{
			node->proof = INF;
			node->disproof = 0;
			for (int i = 0; i < node->childAmount; i++) {
				node->disproof = node->disproof + node->children.get(i)->disproof;
				if (node->children.get(i)->proof < node->proof)
					node->proof = node->children.get(i)->proof;
			}
		}
	}
	else
	{
		if (node->value == 30)
		{
			node->proof = 0;
			node->disproof = INF;
		}
		if (node->value == -30 || node->value == 4)
		{
			node->proof = INF;
			node->disproof = 0;
		}
		if (node->value == 0)
		{
			node->proof = 1;
			node->disproof = 1;
		}
	}
}

node* provingNode(node* node)
{
	while(node->expanded == true)
	{ 
			if (node->type == 0)
			{
				for (int i = 0; i < node->childAmount; i++)
				{
					if (node->proof == node->children.get(i)->proof)
					{
						node = node->children.get(i);
						break;
					}
				}
			}
			else
			{
				for (int i = 0; i < node->childAmount; i++)
				{
					if (node->disproof == node->children.get(i)->disproof)
					{
						node = node->children.get(i);
						break;
					}
				}
			}
	}
	return node;
}

void expandNode(int n, int m, int k, int& player, int** board, node* curr)
{
	int count = 0;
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
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (board[i][j] == 0)
			{
				struct node* temp = new node;
				board[i][j] = player;
				temp->value = checkWin(n, m, k, board);
				temp->parent = curr;
				if (curr->type == 0)
				{
					temp->type = 1;
				}
				else
				{
					temp->type = 0;
				}
				setProof(temp);
				curr->children.push(temp);
				board[i][j] = 0;
				if ((curr->type == 0 && temp->proof == 0) || (curr->type == 1 && temp->disproof == 0))
					break;
			}
		}
	}
	if (player == 1)
	{
		player = 2;
	}
	else
	{
		player = 1;
	}
		curr->childAmount = count;
		curr->expanded = true;
}

void deleteSubtree(node* node)
{
	for (int i = 0; i < node->childAmount; i++)
	{
		if (node->children.get(i)->expanded == true)
		{
			deleteSubtree(node->children.get(i));
		}
		else
		{
			free(node->children.get(i));
		}
	}
}

node* updateAncestors(node* curr, node* root)
{
	do {
		int oldProof = curr->proof;
		int oldDisproof = curr->disproof;
		setProof(curr);
		if (curr->proof == oldProof && curr->disproof == oldDisproof)
			return curr;
		if (curr->proof == 0 || curr->disproof == 0)
		{
			deleteSubtree(curr);
		}
		if (curr == root)
		{
			return curr;
		}
		curr = curr->parent;
	} while (true);
}

void PNsearch(int n, int m, int k, int& player, int** board, node* root)
{
	root->value = checkWin(n, m, k, board);
	setProof(root);
	node* temp = root;
	while (root->proof != 0 && root->disproof != 0)
	{
		node* mostProving = provingNode(temp);
		expandNode(n, m, k, player, board, mostProving);
		temp = updateAncestors(mostProving, root);
	}
}

void solveGameState(int n, int m, int k, int player, int** board)
{
	struct node* root = new node;
	root->parent = NULL;
	int win = checkWin(n, m, k, board);
	if (win == 30)
	{
		cout << "FIRST_PLAYER_WINS" << "\n";
		return;
	}
	else if (win == -30)
	{
		cout << "SECOND_PLAYER_WINS" << "\n";
		return;
	}
	int count = 0;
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
	if (count == 0)
	{
		cout << "BOTH_PLAYERS_TIE" << "\n";
		return;
	}
	PNsearch(n, m, k, player, board, root);
	if (root->proof == 0 && root->disproof == INF)
	{
		cout << "FIRST_PLAYER_WINS" << "\n";
	}
	else
	{

	}
}

void commandInterpreter(string command)
{

	if (command == "SOLVE_GAME_STATE")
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
		clearMemory(n, board);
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