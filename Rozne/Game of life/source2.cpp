#include "source2.hpp"
const bool nadalZywy[9] = { 0, 0, 1, 1, 0, 0, 0, 0, 0 };
const bool narodziny[9] = { 0, 0, 0, 1, 0, 0, 0, 0, 0 };
void gra(bool tab[24][72], bool tab2[24][72])
{
	for (int i = 1; i < 24; i++)
	{
		for (int j = 1; j < 71; j++)
		{
			int zywy = 0;
			if (tab[i - 1][j])
			{
				zywy++;
			}
			if (tab[i][j - 1])
			{
				zywy++;
			}
			if (tab[i][j + 1])
			{
				zywy++;
			}
			if (tab[i - 1][j - 1])
			{
				zywy++;
			}
			if (tab[i - 1][j + 1])
			{
				zywy++;
			}
			if (tab[i + 1][j])
			{
				zywy++;
			}
			if (tab[i + 1][j - 1])
			{
				zywy++;
			}
			if (tab[i + 1][j + 1])
			{
				zywy++;
			}
			if (tab[i][j])
			{
				for (int k = 0; k < 9; k++)
				{
					if (nadalZywy[k] && zywy == k)
					{
						tab2[i][j] = true;
						break;
					}
					else
					{
						tab2[i][j] = false;
					}
				}
					/*if (zywy == 2 || zywy == 3)
					{
						tab2[i][j] = true;
					}
					else
					{
						tab2[i][j] = false;
					}*/
			}
			else
			{
				for (int k = 0; k < 9; k++)
				{
					if (zywy == k && narodziny[k])
					{
						tab2[i][j] = true;
						break;
					}
				}
				/*if (zywy == 3)
				{
					tab2[i][j] = true;
				}*/
			}
		}
	}
	for (int i = 0; i < 25; i++)
	{
		tab2[i][0] = false;
		tab2[i][71] = false;
	}
	for (int i = 0; i < 72; i++)
	{
		tab2[0][i] = false;
		tab2[24][i] = false;
	}
}
