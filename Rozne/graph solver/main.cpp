#include <iostream>

using namespace std;

/*struct Graph {
	Graph* neighbours;
	int id; // 
};*/


void Q1(int* graphDegrees, int maxDegree, int n)
{
	//cout << "\n\n";
	int* sort = new int[maxDegree+1]; // create sort array with size of maximum degree
	for (int i = 0; i < maxDegree+1; i++) 
	{
		sort[i] = 0;
	}
	for (int i = 0; i < n; i++) // bucket sort
	{
		sort[graphDegrees[i]]++;
	}
	for (int i = maxDegree; i >= 0; i--)
	{
		for (int j = 0; j < sort[i]; j++)
		{
			cout << i << " ";
		}
	}
	//cout << "\n";
	delete[] sort;
}

void DFS(int* graphDegrees, int** neighbours, int n, bool* visited, int number)
{
	visited[number] = true;
	for (int i = 0; i < graphDegrees[number]; i++)
	{

		if (visited[neighbours[number][i] - 1] == false)
		{
			DFS(graphDegrees, neighbours, n, visited, neighbours[number][i] - 1);
		}
	}
}

void Q2(int* graphDegrees, int** neighbours, int n)
{
	bool* visited = new bool[n+1];
	int count = 0;
	for (int i = 0; i < n + 1; i++)
	{
		visited[i] = false;
	}
	for (int i = 0; i < n; i++)
	{
		if (visited[i] == false)
		{
			if (graphDegrees[i] > 0)
			{
				count++;
				DFS(graphDegrees, neighbours, n, visited, i);
				/*cout << "\n";
				for (int j = 1; j < n + 1; j++)
				{
					cout << visited[j] << " ";
				}*/
			}
			else
			{
				count++;
			}
		}
	}
	cout <<"\n" << count << "\n";
	//Q8(n, edges);
	delete[] visited;
}

void Q3()
{
	cout << "?\n";
}
void Q4()
{
	cout << "?\n";
}
void Q5()
{
	cout << "?\n";
}
void Q6a(int* graphDegrees, int** neighbours, int n)
{
	int* colours = new int[n + 1];
	bool* remained = new bool[n + 1];
	bool flag = false;
	int highestColor = -1;
	for (int i = 0; i < n + 1; i++)
	{
		colours[i] = -1;
		remained[i] = true;
	}
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < graphDegrees[i]; j++)
		{
			if (colours[neighbours[i][j]] != -1)
			{
				remained[colours[neighbours[i][j]]] = false;
				if (highestColor < colours[neighbours[i][j]])
				{
					highestColor = colours[neighbours[i][j]];
				}
			}
		}
		for(int k = 1; k<=n+1; k++)
		{
			if (flag == false)
			{
				if (remained[k])
				{
					colours[i + 1] = k;
					flag = true;
				}
				else
				{
					remained[k] = true;
				}
			}
			else
			{
				remained[k] = true;
			}
			if (k > highestColor)
			{
				break;
			}
		}
		highestColor = -1;
		flag = false;
		/*for (int k = 0; k < n + 1; k++)
		{
			remained[k] = true;
		}*/
	}
	for (int i = 1; i < n+1; i++)
	{
		cout << colours[i] << " ";
	}
	cout << "\n";
	delete[] colours;
	delete[] remained;
	//cout << "?\n";
}
void Q6b()
{
	cout << "?\n";
}
void Q6c()
{
	cout << "?\n";
}
void Q7()
{
	cout << "?\n";
}

void Q8(int* graphDegrees, int** neighbours, int sum, int n)
{
	/*
	int** edges = new int* [sum];
	int counter = 0;
	bool flag = false;
	for (int i = 0; i < sum; i++)
	{
		edges[i] = new int[2];
	}
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < graphDegrees[i]; j++)
		{
			for (int k = 0; k < counter; k++)
			{
				if (i == edges[k][1] && neighbours[i][j] == edges[k][0])
				{
					flag = true;
					break;
				}
			}
			if (flag == true)
			{
				flag = false;
				continue;
			}
			else
			{
				edges[counter][0] = i;
				edges[counter][1] = neighbours[i][j];
				counter++;
			}
		}
	}
	if (sum % 2 == 1)
	{
		sum -= 1;
	}*/
	//int edges = sum / 2;
	//int complementEdges = (n * (n - 1)) / 2 - edges;
	//cout << complementEdges << "\n";
	cout << "?\n";
}

int main()
{
	cin.tie(0);
	ios_base::sync_with_stdio(0);
	int k;
	cin >> k;
	for (int i = 0; i<k; i++) // iterate data sets
	{
		int n;
		cin >> n;
		int* graphDegrees = new int[n];
		int sum = 0;
		int** neighbours = new int* [n+1];
		int maxDegree = -1;
		for (int j = 0; j < n; j++) // iterate single data set
		{

			int s;
			cin >> s;
			sum += s;
			neighbours[j] = new int[s];
			if (s > maxDegree)
			{
				maxDegree = s;
			}
			graphDegrees[j] = s;
			for (int k = 0; k < s; k++) // iterate single vertex
			{
				int rr;
				cin >> rr;
				neighbours[j][k] = rr;
			}
		}
		/*cout << "\n\n";
		for (int ff = 0; ff < n; ff++)
		{
			cout << graphDegrees[ff] << " ";
		}*/



		Q1(graphDegrees, maxDegree, n);
		//cout << "\n\n";
		Q2(graphDegrees, neighbours, n);
		//cout << "\n\n";
		Q3(); Q4();Q5();
		Q6a(graphDegrees, neighbours, n);
		Q6b();Q6c();Q7();
		Q8(graphDegrees, neighbours, sum, n);

		for (int l = 0; l < n; l++)
		{
			delete[] neighbours[l];
		}
		delete[] neighbours;
		delete[] graphDegrees;
		//freeMemory(graphDegrees, n);
	}
	return 0;
}