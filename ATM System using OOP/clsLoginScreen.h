#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "Global.h"
#include "clsMainMenuScreen.h"

using namespace std;

class clsLoginScreen : protected clsScreen
{
private :
	static bool _Login()
	{
		bool IsLoginFaild = false;
		string AccountNumber, PinCode;
		short Trials = 0;

		do
		{
			
			if (IsLoginFaild == true)
			{
				cout << "\nInvalid Account number or pin code !";
				Trials++;
				cout << "\nYou have " << 3 - Trials << " trial(s) .\n";
			}

			if (Trials == 3)
			{
				cout << "\nYou are locked after " << Trials << " trials . \n";
				return false;
			}

			cout << "\nEnter  account number ? ";
			cin >> AccountNumber;

			cout << "\nEnter pin code ? ";
			cin >> PinCode;

			CurrentClient = clsBankClient::Find(AccountNumber, PinCode);

			IsLoginFaild = CurrentClient.IsEmpty();

		} while (IsLoginFaild);

		clsMainMenuScreen::ShowMainMenuScreen();

	}

public:
	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t Login Screen ");
		return _Login();
	
	}
};


