#include <iostream>
#include <cstdlib>
#include <Windows.h>
#include <time.h>
#include "source2.hpp"
#include "source3.hpp"
#include "source4.hpp"
using namespace std;
int main()
{
	srand(time(NULL));
	bool tab[25][72] = { false };
	bool tab2[25][72] = { false };
	for (int i = 0; i < 800; i++)
	{
		tab[1 + rand() % 24][1 + rand() % 71] = true;
	}
	while (true)
	{
		gra(tab, tab2);
		wypisz(tab);
		przepisz(tab, tab2);
		Sleep(1);
		system("CLS");
	}
	return 0;
}