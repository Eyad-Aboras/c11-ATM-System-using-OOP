#pragma once
#include <iostream>
#include "Global.h"
#include "clsScreen.h"

using namespace std;

class clsCheckBalanceScreen : protected clsScreen
{
public :
	static void ShowCheckBalnceScreen()
	{
		_DrawScreenHeader("\t Check Balance Screen");

		cout << "\t\t\t\t\t Your balance is : " << CurrentClient.AccountBalance << endl;

	}
};

