#pragma once
#include <iostream>
#include "clsScreen.h"
#include "Global.h"
#include "clsInputValidate.h"

using namespace std;

class clsUdateInfoScreen : protected clsScreen
{
private :
	static void _ReadClientInfo(clsBankClient& Client)
	{
		cout << "\nEnter First Name : ";
		Client.FirstName = clsInputValidate::ReadString();

		cout << "\nEnter Last Name : ";
		Client.LastName = clsInputValidate::ReadString();

		cout << "\nEnter Email     : ";
		Client.Email = clsInputValidate::ReadString();

		cout << "\nEnter Phone   : ";
		Client.Phone = clsInputValidate::ReadString();

		cout << "\nEnter Pin Code : ";
		Client.PinCode = clsInputValidate::ReadString();

		cout << "\nEnter Balance : ";
		Client.AccountBalance = clsInputValidate::ReadNumber <float>();

	}

	static void _PrintClient(clsBankClient Client)
	{
		cout << "\n Your info :";
		cout << "\n_____________________________\n";
		cout << "\nFirst Name  : " << Client.FirstName;
		cout << "\nLast Name   : " << Client.LastName;
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nEmail       : " << Client.Email;
		cout << "\nPhone       : " << Client.Phone;
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nPin Code    : " << Client.PinCode;
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n_____________________________" << endl;
	}

public :
	
	static void ShowUdateInfoScreen()
	{
		_DrawScreenHeader("\t Update info Screen ");
		 
		
		_PrintClient(CurrentClient);

		cout << "\nAre you sure you want to update your info ? y/n ? ";
		char Answer = 'n';
		cin >> Answer;

		if (toupper(Answer) == 'Y')
		{
			cout << "\nUdate info : \n";
			cout << "\n__________________\n";


			_ReadClientInfo(CurrentClient);
			CurrentClient.Save();
			_PrintClient(CurrentClient);
		}

	}
};

