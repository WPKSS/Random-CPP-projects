#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <stdlib.h>
#define M 1000000007
#define INF 1000000007
using namespace std;

class GraphNode
{
public:
	char name[100];
	GraphNode* next;
	int time;
	int number;
	GraphNode* tail;
};

class HashTable
{
public:
	HashTable* nextObject;
	GraphNode* city;
	bool wasVisited = false;
};

class Queue
{
public:
	Queue* next;
	Queue* tail;
	int time;
	int number;
};

class PriorityQueue
{
public:
	PriorityQueue* next;
	int time;
	int number;
	char* name;
};

void addPQ(PriorityQueue** queue, int time, int number, char* name)
{
	PriorityQueue* temp = new PriorityQueue();
	temp->time = time;
	temp->number = number;
	temp->name = name;
	if (*queue == NULL)
	{
		temp->next = NULL;
		*queue = temp;
		return;
	}
	else
	{
		PriorityQueue* newPQ = *queue;
		if (newPQ->time >= temp->time)
		{
			temp->next = *queue;
			*queue = temp;
			return;
		}
		while (newPQ->next != NULL)
		{
			if (newPQ->next->time >= temp->time)
			{
				temp->next = newPQ->next;
				newPQ->next = temp;
				return;
			}
			newPQ = newPQ->next;
		}
		temp->next = NULL;
		newPQ->next = temp;
		return;
	}
}

void popPQ(PriorityQueue** queue)
{
	PriorityQueue* temp = *queue;
	if ((*queue)->next == NULL)
	{
		*queue = NULL;
		free(temp);
		return;
	}
	*queue = (*queue)->next;
	free(temp);
}

void removeQueue(Queue** queue)
{
	Queue* temp = *queue;
	if (temp->next == NULL)
	{

		*queue = NULL;
		free(temp);
	}
	else if (temp->next != NULL)
	{
		if(temp->next->next != NULL)
			temp->next->tail = temp->tail;
		else
		{
			temp->next->tail = temp->next;;
		}
		*queue = temp->next;
		free(temp);
	}
}

void addQueue(Queue** queue, int number, int time)
{
	Queue* newQueue = new Queue();
	newQueue->number = number;
	newQueue->time = time;
	newQueue->next = NULL;
	Queue* temp = *queue;
	if (temp == NULL)
	{
		temp = newQueue;
		temp->tail = temp;
		*queue = newQueue;
	}
	else if (temp->next == NULL)
	{
		temp->next = newQueue;
		*queue = temp;
	}
	else
	{
		temp->tail = temp->tail->next;
		temp = temp->tail;
		temp->next = newQueue;
	}
}

void addEdge(GraphNode** graph, int from, int to, int time)
{
	GraphNode* newEdge = new GraphNode();
	newEdge->number = to;
	newEdge->time = time;
	newEdge->next = NULL;
	GraphNode* temp = new GraphNode();
	if (graph[from]->tail != NULL)
	{
		temp = graph[from]->tail;
		temp->next = newEdge;
		temp->tail = newEdge;
		graph[from]->tail = newEdge;
	}
	else
	{
		graph[from]->next = newEdge;
		graph[from]->tail = newEdge;
	}
}

void addEdgeMap(GraphNode* node, int to, int time, char* name)
{
	GraphNode* newEdge = new GraphNode();
	newEdge->number = to;
	newEdge->time = time;
	newEdge->next = NULL;
	strcpy(newEdge->name, name);
	if (node->tail != NULL)
	{
		node->tail->next = newEdge;
		node->tail = newEdge;
	}
	else
	{
		node->next = newEdge;
		node->tail = newEdge;
	}
}

long long hashName(char* name, int* pow, int cityCount)
{
	long long hashNumber = 0;
	for (int i = 0; i < strlen(name); i++)
	{
		hashNumber += (name[i]  * (pow[i] % cityCount)) % cityCount;
		hashNumber %= cityCount;
	}
	return hashNumber;
}

void addObject(GraphNode* node, HashTable** map, int* pow, int cityCount)
{
	int hashNumber = hashName(node->name, pow, cityCount);
	if (map[hashNumber] == NULL)
	{
		HashTable* newTable = new HashTable();
		newTable->nextObject = NULL;
		newTable->city = node;
		map[hashNumber] = newTable;
	}
	else
	{
		HashTable* temp = map[hashNumber];
		while (temp->nextObject != NULL)
		{
			temp = temp->nextObject;
		}
		HashTable* newTable = new HashTable();
		newTable->nextObject = NULL;
		newTable->city = node;
		temp->nextObject = newTable;
	}
}


char* readCityName(char** board, int Y, int X, int w, int h, int** nodes)
{
	// h w
	bool flag = false;
	int posX = 0, posY = 0, substract, add, k = 0;
	char name[1000];
	for (int i = Y - 1; i < Y + 2; i++)
	{
		if (i < 0 || i == h)
		{
			continue;
		}
		for (int j = X - 1; j < X + 2; j++)
		{
			if (j < 0 || j == w)
			{
				continue;
			}
			if (board[i][j] != '*' && board[i][j] != '.' && board[i][j] != '#')
			{
				if (nodes[i][j] == -2)
				{
					continue;
				}
				posX = j; posY = i;
				flag = true;
				break;
			}
		}
		if (flag == true)
		{
			break;
		}
	}
	if (posX-1 >= 0)
	{
		while (board[posY][posX - 1] != '*' && board[posY][posX - 1] != '.' && board[posY][posX - 1] != '#')
		{
			posX--;
			if (posX - 1 < 0)
			{
				break;
			}
		}
	}
	if (posX + 1 < w)
	{
		while (board[posY][posX + 1] != '*' && board[posY][posX + 1] != '.' && board[posY][posX + 1] != '#')
		{
			nodes[posY][posX] = -2;
			name[k] = board[posY][posX];
			posX++; k++;
			if (posX + 1 == w)
			{
				break;
			}
		}
		name[k] = board[posY][posX]; name[k + 1] = '\0';
	}
	else
	{
		name[k] = board[posY][posX]; name[k + 1] = '\0';
	}
	return name;
}

void flightManager(HashTable** map, int* pow, int cityCount, char* name1, char* name2, int time)
{
	HashTable* table = map[hashName(name1, pow, cityCount)];
	GraphNode* temp = table->city;
	while (strcmp(name1, temp->name) != 0)
	{
		if (table->nextObject == NULL)
		{
			return;
		}
		table = table->nextObject;
		temp = table->city;
	}
	if (temp->next != NULL)
	{
		while (temp->next != NULL)
		{
			temp = temp->next;
			if (strcmp(name2, temp->name) == 0)
			{
				if (time < temp->time)
				{
					temp->time = time;
					return;
				}
			}
		}
		if (strcmp(name2, temp->name) != 0)
		{
			temp = table->city;
			addEdgeMap(temp, hashName(name2, pow, cityCount), time, name2);
		}
	}
	else
	{
		temp = table->city;
		addEdgeMap(temp, hashName(name2, pow, cityCount), time, name2);
	}
}

void BFS(GraphNode** graph, HashTable** map, int numberNode, int* pow, int cityCount)
{
	for (int i = 0; i < numberNode; i++)
	{
		if (graph[i]->name[0] != '#')
		{
			bool* isVisited = new bool[numberNode]();
			int hashNumber = hashName(graph[i]->name, pow, cityCount);
			GraphNode* toAdd = new GraphNode(); strcpy(toAdd->name, graph[i]->name); toAdd->number = hashNumber;
			Queue* queue = NULL;
			GraphNode* node = graph[i];
			isVisited[i] = true;
			addQueue(&queue, node->number, 0);
			while (queue != NULL)
			{
				node = graph[queue->number];
				while (node->next != NULL)
				{
					node = node->next;
					if (isVisited[node->number] == false)
					{
						if (graph[node->number]->name[0] != '#')
						{
							addEdgeMap(toAdd, hashName(graph[node->number]->name, pow, cityCount), queue->time+1, graph[node->number]->name);
							isVisited[node->number] = true;
							addQueue(&queue, node->number, queue->time + 1);
							continue;
						}
						isVisited[node->number] = true;
						addQueue(&queue, node->number, queue->time + 1);
					}
				}
				removeQueue(&queue);
			}
				addObject(toAdd, map, pow, cityCount);
		}
	}
}

PriorityQueue* Dijkstra(HashTable** map, HashTable** distances, int cityCount, int* pow, GraphNode* beginNode, int& counter, GraphNode* endNode)
{
	PriorityQueue* prioQueue = NULL;
		int hashNumber;
		GraphNode* node = new GraphNode();
		HashTable* temp = new HashTable();
		int flag = 0;
		PriorityQueue* queue = NULL;
		for (int i = 0; i < cityCount; i++)
		{
			if (map[i] != NULL && flag == 0)
			{
				temp = map[i];
				hashNumber = hashName(temp->city->name, pow, cityCount);
				strcpy(node->name, temp->city->name);
				node->time = INF;
				node->number = temp->city->number;
				if (distances[i] == NULL)
				{
					addObject(node, distances, pow, cityCount);
				}
				else
				{
					distances[i]->city = node;
				}
				flag = 1;

			}
			else if (map[i] != NULL)
			{
				temp = map[i];
				node = new GraphNode();
				strcpy(node->name, temp->city->name);
				node->time = INF;
				node->number = temp->city->number;
				if (distances[i] == NULL)
				{
					addObject(node, distances, pow, cityCount);
				}
				else
				{
					distances[i]->city = node;
				}
			}
			else
			{
				continue;
			}
			temp = map[i];
			while (temp->nextObject != NULL)
			{
				temp = temp->nextObject;
				node = new GraphNode();
				strcpy(node->name, temp->city->name);
				node->time = INF;
				node->number = temp->city->number;
				HashTable* tab = distances[i];
				if (tab->nextObject == NULL)
				{
					addObject(node, distances, pow, cityCount);
				}
				else
				{
					tab = tab->nextObject;
					tab->city = node;
				}
			}
		}
		
		HashTable* changer = distances[beginNode->number];
		while (strcmp(changer->city->name, beginNode->name) != 0)
		{
			if (changer->nextObject != NULL)
			{
				changer = changer->nextObject;
			}
			else
			{

			}
		}
		changer->city->time = 0; changer->wasVisited = true;
		addPQ(&prioQueue, 0, beginNode->number, beginNode->name);
	while (prioQueue != NULL)
	{
		HashTable* temp = map[prioQueue->number];
		HashTable* vertex = distances[prioQueue->number];
		while (strcmp(temp->city->name, prioQueue->name) != 0)
		{
			if (temp->nextObject != NULL)
			{
				vertex = vertex->nextObject;
				temp = temp->nextObject;
			}
		}
		GraphNode* adj = temp->city;
		while (adj->next != NULL)
		{
			adj = adj->next;
			temp = distances[adj->number];
			while (strcmp(temp->city->name, adj->name) != 0)
			{
				if (temp->nextObject != NULL)
				{
					temp = temp->nextObject;
				}
			}
			if (temp->city->time > vertex->city->time + adj->time)
			{
				if (temp->wasVisited == false)
				{
					counter++;
					temp->wasVisited = true;
				}
				if (temp->city->next == NULL)
				{
					temp->city->next = new GraphNode();
				}
					strcpy(temp->city->next->name, prioQueue->name);
				temp->city->time = vertex->city->time + adj->time;
				addPQ(&queue, temp->city->time, temp->city->number, temp->city->name);
				addPQ(&prioQueue, temp->city->time, adj->number, adj->name);
			}
		}
		temp->wasVisited = true;
		popPQ(&prioQueue);
	}
	return queue;
}


void output(HashTable** map, HashTable** distances, int cityCount, int* pow)
{
	int q;
	cin >> q;
	char name1[100]; char name2[100]; bool type;
	for (int i = 0; i < q; i++)
	{
		int counter = 0;
		cin >> name1 >> name2 >> type;
		GraphNode* beginNode = new GraphNode(); strcpy(beginNode->name, name1); beginNode->number = hashName(name1, pow, cityCount); beginNode->time = 0;
		HashTable* table = map[hashName(name1, pow, cityCount)];
		HashTable* secondTable = new HashTable();
		//GraphNode* temp = table->city;
			PriorityQueue* queue = Dijkstra(map, distances, cityCount, pow, beginNode, counter, NULL);
			int hashCode = hashName(name2, pow, cityCount);
			secondTable = distances[hashCode];
			while (strcmp(secondTable->city->name, name2) != 0)
			{
				if (secondTable->city->next != NULL)
				{
					secondTable->city = secondTable->city->next;
				}
			}
			int result = secondTable->city->time;
		}
	}

int main()
{
	ios_base::sync_with_stdio(0);
	int capacity = 1;
	int capacitySecond = 1;
	int w, h;
	cin >> w >> h;
	char** board = new char* [h];
	int** nodes = new int* [h];
	int* cordX = new int[capacitySecond]; int* cordY = new int[capacitySecond];
	char name[100];
	int cityCount = 0;
	int objects = 0;
	int numberNode = 0;
	int pow[100]; pow[0] = 1;
	for (int i = 1; i <= 99; i++)
	{
		pow[i] = (pow[i - 1] * 29) % M;
	}
	GraphNode** graph = new GraphNode * [capacity];
	for (int i = 0; i < h; i++)
	{
		board[i] = new char[w];
		nodes[i] = new int[w];
	}
	for (int i = 0; i < h; i++)
	{
		for (int j = 0; j < w; j++)
		{
			char input;
			cin >> input;
			board[i][j] = input;
			if (input == '*' || input == '#')
			{
				if (numberNode == capacity)
				{
					capacity *= 2;
					graph = (GraphNode**)realloc(graph, capacity * (sizeof(GraphNode)));
					graph[numberNode] = new GraphNode();
				}
				else
				{
					graph[numberNode] = new GraphNode();
				}
				if (input == '*')
				{
					if (cityCount == capacitySecond)
					{
						capacitySecond *= 2;
						cordX = (int*)realloc(cordX, capacitySecond * sizeof(int));
						cordY = (int*)realloc(cordY, capacitySecond * sizeof(int));
					}
					graph[numberNode]->number = numberNode;
					cordY[cityCount] = i; cordX[cityCount] = j;
					cityCount++;
				}
				else if (input == '#')
				{
					strcpy(graph[numberNode]->name, "#");
				}
				objects++;
				nodes[i][j] = numberNode;
				if (i - 1 >= 0)
				{
					if (nodes[i-1][j] != -1)
					{
						addEdge(graph, numberNode, nodes[i - 1][j], 1);
						addEdge(graph, nodes[i - 1][j], numberNode, 1);
					}
				}
				if (j - 1 >= 0)
				{
					if (nodes[i][j-1] != -1)
					{
						addEdge(graph, numberNode, nodes[i][j - 1], 1);
						addEdge(graph, nodes[i][j - 1], numberNode, 1);
					}
				}
				numberNode++;
			}
			else
			{
				nodes[i][j] = -1;
			}
		}
	}
	HashTable** map = new HashTable * [cityCount];
	HashTable** distances = new HashTable * [cityCount];
	for (int i = 0; i < cityCount; i++)
	{
		map[i] = NULL;
		distances[i] = NULL;
		strcpy(graph[nodes[cordY[i]][cordX[i]]]->name, readCityName(board, cordY[i], cordX[i], w, h, nodes));
	}
	BFS(graph, map, numberNode, pow, cityCount);
	int k;
	cin >> k;
	for (int i = 0; i < k; i++)
	{
		char name1[100]; char name2[100]; int time;
		cin >> name1 >> name2 >> time;
		flightManager(map, pow, cityCount, name1, name2, time);
	}
	int counter = 1;
	output(map, distances, cityCount, pow);
	for (int i = 0; i < cityCount; i++)
	{
		HashTable* iterate = distances[i];
		while (iterate != NULL)
		{
			cout << "Neighbour " << iterate->city->name << ": number " << iterate->city->number << ". Time: " << iterate->city->time << endl;
			iterate = iterate->nextObject;
		}
	}
	for (int i = 0; i < cityCount; i++)
	{
		if (map[i] != NULL)
		{
			while (map[i] != NULL)
			{
				GraphNode* node = map[i]->city;
				cout << node->name << " neighbours : (number: " << node->number <<")" << endl;
				while (node->next != NULL)
				{
					node = node->next;
					cout << node->name << ": " << node->number << " " << node->time <<endl;
				}
				map[i] = map[i]->nextObject;
			}
		}
	}
	return 0;
}