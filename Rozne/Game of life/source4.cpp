#include "source4.hpp"
void przepisz(bool tab[24][72], bool tab2[24][72])
{
	for (int i = 0; i < 25; i++)
	{
		for (int j = 0; j < 72; j++)
		{
			tab[i][j] = tab2[i][j];
		}
	}
}