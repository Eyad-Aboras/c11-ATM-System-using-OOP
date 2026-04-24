#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;

class clsNormalWithdrawScreen : protected clsScreen
{
private:
	static short _ReadAmount()
	{
		cout << "\nEnter an amount that is a multiple of 5 ? ";
		float WithdrawAmount = clsInputValidate::ReadNumberthatIsMultipleOf <int>(5, "\nEnter an amount that is a multiple of 5 ? ");
		return WithdrawAmount;
	}

	static void _ContinueWithNormalWithdraw()
	{
		cout << "\n\nPress any key to continue...";
		system("pause>0");
		system("cls");
		ShowNormalWithdrawScreen();
	}

	static void _NormalWithdraw()
	{
		short WithdrawAmount = _ReadAmount();

		if (WithdrawAmount <= 0)
		{ 
			cout << "\n the amount you entered is invalid \n";
			_ContinueWithNormalWithdraw();
		}

		else if  (WithdrawAmount > CurrentClient.AccountBalance )
		{
			cout << "\n The amount exceeds your balance , make another choice : ";
			_ContinueWithNormalWithdraw();
		}

		else {
			cout << "\nAre you sure you want perform this transaction ? y/n ? ";
			char Answer = 'n';
			cin >> Answer;

			if (toupper(Answer) == 'Y')
			{
				CurrentClient.Withdraw(WithdrawAmount);
				cout  << "\n\nDone Successfully :-) \n";
				cout << "" << "\nNew balance is : " << CurrentClient.AccountBalance;
			}
		}
	}

public :

	static void ShowNormalWithdrawScreen()
	{
		_DrawScreenHeader("\tNormal Withdraw Screen ");
		_NormalWithdraw();
	}
};

