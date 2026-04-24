#pragma once
#include <iostream>
#include "clsScreen.h"
#include "Global.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;

class clsDepositScreen : protected clsScreen 
{
private :
	static float _ReadAmount()
	{
		cout << "\nEnter a positive deposit amount ? ";
		float Amount = clsInputValidate::ReadAPositiveNumber <float >("\nEnter a positive deposit amount ? ");
		return Amount;
	}


public :

	static void ShowDepositScreen()
	{
		_DrawScreenHeader("\t Deposit Screen");

		
		CurrentClient.Deposit(_ReadAmount());
		cout << "\n\nDone Successfully :-) ";
		cout << "\nNew balance is : " << CurrentClient.AccountBalance;

	}
};

