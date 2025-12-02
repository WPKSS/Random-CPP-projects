#include <iostream>
using namespace std;

class Ship {
public:
	int positionX, positionY;
	int placed;
	int direction;
};

class Player {
public:
	void setAmount(int tag, int number)
	{
		if (number > 10)
		{
			if (tag == 0)
			{
				CAR = new Ship[10];
			}
			else if (tag == 1)
			{
				BAT = new Ship[10];
			}
			else if (tag == 2)
			{
				CRU = new Ship[10];
			}
			else if (tag == 3)
			{
				DES = new Ship[10];
			}
			return;
		}
		if (tag == 0)
		{
			CAR = new Ship[number];
		}
		else if (tag == 1)
		{
			BAT = new Ship[number];
		}
		else if (tag == 2)
		{
			CRU = new Ship[number];
		}
		else if (tag == 3)
		{
			DES = new Ship[number];
		}
	}
	Ship* CAR = new Ship[1];
	int CARAmount;
	Ship* BAT = new Ship[2];
	int BATAmount;
	Ship* CRU = new Ship[3];
	int CRUAmount;
	Ship* DES = new Ship[4];
	int DESAmount;
	int totalAmount;
	int placedCAR = 0;
	int placedBAT = 0;
	int placedCRU = 0;
	int placedDES = 0;
};

int main()
{
	Player playerA;
	Player playerB;
	int turn = 0;
	int BOARD[21][10] = { 0 };
	char XD[100];
	int state = 0;
	while (true)
	{
		cin >> XD;

		if (strcmp(XD, "[state]") == 0) 
		{
			while (state == 0)
			{
				cin >> XD;
				if (strcmp(XD, "[state]") == 0)
				{
					break;
				}
				if (strcmp(XD, "SET_FLEET") == 0)
				{
					char P;
					cin >> P;
					if (P == 'A')
					{
						int numberCAR, numberBAT, numberCRU, numberDES;
						cin >> numberCAR >> numberBAT >> numberCRU >> numberDES;
						playerA.totalAmount = numberCAR + numberBAT + numberCRU + numberDES;
						playerA.setAmount(0, numberCAR);
						playerA.CARAmount = numberCAR;
						playerA.setAmount(1, numberBAT);
						playerA.BATAmount = numberBAT;
						playerA.setAmount(2, numberCRU);
						playerA.CRUAmount = numberCRU;
						playerA.setAmount(3, numberDES);
						playerA.DESAmount = numberDES;
					}
					else if (P == 'B')
					{
						int numberCAR, numberBAT, numberCRU, numberDES;
						cin >> numberCAR >> numberBAT >> numberCRU >> numberDES;
						playerB.totalAmount = numberCAR + numberBAT + numberCRU + numberDES;
						playerB.setAmount(0, numberCAR);
						playerB.CARAmount = numberCAR;
						playerB.setAmount(1, numberBAT);
						playerB.BATAmount = numberBAT;
						playerB.setAmount(2, numberCRU);
						playerB.CRUAmount = numberCRU;
						playerB.setAmount(3, numberDES);
						playerB.DESAmount = numberDES;
					}
				}
			}
		}
		else if (strcmp(XD, "[PlayerA]") == 0)
		{
			while (state == 0)
			{
				cin >> XD;
				if (strcmp(XD, "[PlayerA]") == 0)
				{
					break;
				}
				if (strcmp(XD, "PLACE_SHIP") == 0)
				{
					char name[100], direction;
					int x, y, digit;
					cin >> x >> y >> direction >> digit >> name;
					if (x > 9 && x<0)
					{
						cout << "INVALID OPERATION: NOT IN STARTING POSITION" << "\n";
					}
					if (strcmp(name, "CAR") == 0)
					{
						if (playerA.placedCAR >= playerA.CARAmount)
						{
							cout << "INVALID OPERATION: ALL SHIPS OF THE CLASS ALREADY SET";
								continue;
						}
						playerA.CAR[digit].positionX = x;
						playerA.CAR[digit].positionY = y;
						playerA.CAR[digit].direction = direction;
						if (playerA.CAR[digit].placed == 1)
						{
							cout << "INVALID OPERATION: SHIP ALREADY PRESENT" << "\n";
							continue;
						}
						if (direction == 'E')
						{
							int good = 1;
							for (int i = x; i < x + 5; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerA.placedCAR++;
								for (int i = x; i < x + 5; i++)
								{
									playerA.CAR[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
						else if (direction == 'W')
						{
							int good = 1;
							for (int i = x; i < x - 5; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerA.placedCAR++;
								for (int i = x; i < x - 5; i++)
								{
									playerA.CAR[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
					}
					else if (strcmp(name, "BAT") == 0)
					{
						if (playerA.placedBAT >= playerA.BATAmount)
						{
							cout << "INVALID OPERATION: ALL SHIPS OF THE CLASS ALREADY SET";
							continue;
						}
						playerA.BAT[digit].positionX = x;
						playerA.BAT[digit].positionY = y;
						playerA.BAT[digit].direction = direction;
						if (playerA.BAT[digit].placed == 1)
						{
							cout << "INVALID OPERATION: SHIP ALREADY PRESENT" << "\n";
							continue;
						}
						if (direction == 'E')
						{
							int good = 1;
							for (int i = x; i < x + 4; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerA.placedBAT++;
								for (int i = x; i < x + 4; i++)
								{
									playerA.BAT[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
						else if (direction == 'W')
						{
							int good = 1;
							for (int i = x; i < x - 4; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerA.placedBAT++;
								for (int i = x; i < x - 4; i++)
								{
									playerA.BAT[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
					}
					else if (strcmp(name, "CRU") == 0)
					{
					if (playerA.placedCRU>= playerA.CRUAmount)
					{
						cout << "INVALID OPERATION: ALL SHIPS OF THE CLASS ALREADY SET";
						continue;
					}
						playerA.CRU[digit].positionX = x;
						playerA.CRU[digit].positionY = y;
						playerA.CRU[digit].direction = direction;
						if (playerA.CRU[digit].placed == 1)
						{
							cout << "INVALID OPERATION: SHIP ALREADY PRESENT" << "\n";
							continue;
						}
						if (direction == 'E')
						{
							int good = 1;
							for (int i = x; i < x + 3; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerA.placedCRU++;
								for (int i = x; i < x + 3; i++)
								{
									playerA.CRU[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
						else if (direction == 'W')
						{
							int good = 1;
							for (int i = x; i < x - 3; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerA.placedCRU++;
								for (int i = x; i < x - 3; i++)
								{
									playerA.CRU[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
					}
					else if (strcmp(name, "DES") == 0)
					{
						if (playerA.placedDES >= playerA.DESAmount)
						{
							cout << "INVALID OPERATION: ALL SHIPS OF THE CLASS ALREADY SET";
							continue;
						}
						playerA.DES[digit].positionX = x;
						playerA.DES[digit].positionY = y;
						playerA.DES[digit].direction = direction;
						if (playerA.DES[digit].placed == 1)
						{
							cout << "INVALID OPERATION: SHIP ALREADY PRESENT" << "\n";
							continue;
						}
						if (direction == 'E')
						{
							int good = 1;
							for (int i = x; i < x + 2; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerA.placedDES++;
								for (int i = x; i < x + 2; i++)
								{
									playerA.DES[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
						else if (direction == 'W')
						{
							int good = 1;
							for (int i = x; i < x - 2; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerA.placedDES++;
								for (int i = x; i < x - 2; i++)
								{
									playerA.DES[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
					}
				}
			}
		}






		else if (strcmp(XD, "[PlayerB]") == 0)
		{
			while (state == 0)
			{
				cin >> XD;
				if (strcmp(XD, "[PlayerA]") == 0)
				{
					break;
				}
				if (strcmp(XD, "PLACE_SHIP") == 0)
				{
					char name[100], direction;
					int x, y, digit;
					cin >> x >> y >> direction >> digit >> name;
					if (x > 20 && x < 10)
					{
						cout << "INVALID OPERATION: NOT IN STARTING POSITION" << "\n";
					}
					if (strcmp(name, "CAR") == 0)
					{
						if (playerB.placedCAR >= playerB.CARAmount)
						{
							cout << "INVALID OPERATION: ALL SHIPS OF THE CLASS ALREADY SET";
							continue;
						}
						playerB.CAR[digit].positionX = x;
						playerB.CAR[digit].positionY = y;
						playerB.CAR[digit].direction = direction;
						if (playerB.CAR[digit].placed == 1)
						{
							cout << "INVALID OPERATION: SHIP ALREADY PRESENT" << "\n";
							continue;
						}
						if (direction == 'E')
						{
							int good = 1;
							for (int i = x; i < x + 5; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerB.placedCAR++;
								for (int i = x; i < x + 5; i++)
								{
									playerB.CAR[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
						else if (direction == 'W')
						{
							int good = 1;
							for (int i = x; i < x - 5; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerB.placedCAR++;
								for (int i = x; i < x - 5; i++)
								{
									playerB.CAR[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
					}
					else if (strcmp(name, "BAT") == 0)
					{
						if (playerB.placedBAT >= playerB.BATAmount)
						{
							cout << "INVALID OPERATION: ALL SHIPS OF THE CLASS ALREADY SET";
							continue;
						}
						playerB.BAT[digit].positionX = x;
						playerB.BAT[digit].positionY = y;
						playerB.BAT[digit].direction = direction;
						if (playerB.BAT[digit].placed == 1)
						{
							cout << "INVALID OPERATION: SHIP ALREADY PRESENT" << "\n";
							continue;
						}
						if (direction == 'E')
						{
							int good = 1;
							for (int i = x; i < x + 4; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerB.placedBAT++;
								for (int i = x; i < x + 4; i++)
								{
									playerB.BAT[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
						else if (direction == 'W')
						{
							int good = 1;
							for (int i = x; i < x - 4; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerB.placedBAT++;
								for (int i = x; i < x - 4; i++)
								{
									playerB.BAT[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
					}
					else if (strcmp(name, "CRU") == 0)
					{
						if (playerB.placedCRU >= playerB.CRUAmount)
						{
							cout << "INVALID OPERATION: ALL SHIPS OF THE CLASS ALREADY SET";
							continue;
						}
						playerB.CRU[digit].positionX = x;
						playerB.CRU[digit].positionY = y;
						playerB.CRU[digit].direction = direction;
						if (playerB.CRU[digit].placed == 1)
						{
							cout << "INVALID OPERATION: SHIP ALREADY PRESENT" << "\n";
							continue;
						}
						if (direction == 'E')
						{
							int good = 1;
							for (int i = x; i < x + 3; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerB.placedCRU++;
								for (int i = x; i < x + 3; i++)
								{
									playerB.CRU[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
						else if (direction == 'W')
						{
							int good = 1;
							for (int i = x; i < x - 3; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerB.placedCRU++;
								for (int i = x; i < x - 3; i++)
								{
									playerB.CRU[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
					}
					else if (strcmp(name, "DES") == 0)
					{
						if (playerB.placedDES >= playerB.DESAmount)
						{
							cout << "INVALID OPERATION: ALL SHIPS OF THE CLASS ALREADY SET";
							continue;
						}
						playerB.DES[digit].positionX = x;
						playerB.DES[digit].positionY = y;
						playerB.DES[digit].direction = direction;
						if (playerB.DES[digit].placed == 1)
						{
							cout << "INVALID OPERATION: SHIP ALREADY PRESENT" << "\n";
							continue;
						}
						if (direction == 'E')
						{
							int good = 1;
							for (int i = x; i < x + 2; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerB.placedDES++;
								for (int i = x; i < x + 2; i++)
								{
									playerB.DES[digit].placed = 1;
									BOARD[i][y] = 1;
								}
							}
						}
						else if (direction == 'W')
						{
							int good = 1;
							for (int i = x; i < x - 2; i++)
							{
								if (BOARD[i][y] == 1)
									good = 0;
							}
							if (good == 1)
							{
								playerB.placedDES++;
								for (int i = x; i < x - 2; i++)
								{
									playerB.DES[digit].placed = 1;
									BOARD[i][y] = 1;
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