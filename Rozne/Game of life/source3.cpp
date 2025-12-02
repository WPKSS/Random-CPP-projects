#include "source3.hpp"
#include <iostream>
using namespace std;
void wypisz(bool tab[25][72]) 
{
	for (int i = 0; i < 25; i++)
	{
		for (int j = 0; j < 72; j++)
		{
			if (tab[i][j])
			{
				cout << "O";
			}
			else
			{
				cout << " ";
			}
		}
		cout << "\n";
	}
}