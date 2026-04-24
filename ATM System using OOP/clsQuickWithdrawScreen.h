#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "Global.h"
#include "clsInputValidate.h"
#include <iomanip>

using namespace std;

class clsQuickWithdrawScreen : clsScreen
{
private :
	static short _ReadQuickWithdrawMenueOption()
	{
		cout << setw(37) << "" << "Choose what withdraw from [1 to 9] ? ";
		short Choice = clsInputValidate::ReadNumberBetween (1, 9, "\nEnter a number between 1 and 9 : ");
		return Choice;
	}

	static short _GetWithdrawAmount(short QuickWithdrawMenueOption)
	{
		switch (QuickWithdrawMenueOption)
		{
		case 1:
			return 20;
			
		case 2:
			return 50;

		case 3:
			return 100;

		case 4:
			return 200;

		case 5:
			return 400;

		case 6:
			return 600;

		case 7 :
			return 800;

		case 8:
			return 1000;

		default :
			return 0;
		}
	}

	static void _PerformQuickWithdrawMenue(short QuickWithdrawMenueOption)
	{
		if (QuickWithdrawMenueOption == 9)
		{
			return;
		}

		short WithdrawAmount = _GetWithdrawAmount(QuickWithdrawMenueOption);

		while (WithdrawAmount > CurrentClient.AccountBalance )
		{
			cout << "\n The amount exceeds your balance , make another choice : ";

			cout << "\n\nPress any key to continue...";
			system("pause>0");
			system("cls");
			ShowQuickWithdrawMenueScreen();

		}
		
		cout << "\nAre you sure you want perform this transaction ? y/n ? ";
		char Answer = 'n';
		cin >> Answer;

		if (toupper(Answer) == 'Y')
		{
			CurrentClient.Withdraw(WithdrawAmount);
			cout << setw(37) << "" << "\n\n Done Successfully :-) \n";
			cout << setw(37) << "" << "\nNew balance is : " << CurrentClient.AccountBalance;
		}
		
	}

public :
	static void ShowQuickWithdrawMenueScreen()
	{
		_DrawScreenHeader("\t Quick Withdraw screen ");

		cout << setw(37) << "" << "==========================================\n";
		cout << setw(37) << "" << "\t\tQuick withdraw menue \n";
		cout << setw(37) << "" << "==========================================\n";
		cout << setw(37) << "" << "\t[1] 20  \t\t[2] 50\n";
		cout << setw(37) << "" << "\t[3] 100 \t\t[4] 200\n";
		cout << setw(37) << "" << "\t[5] 400 \t\t[6] 600\n";
		cout << setw(37) << "" << "\t[7] 800 \t\t[8] 1000\n";
		cout << setw(37) << "" << "\t[9] Exit\n";
		cout << setw(37) << "" << "==========================================\n";
		cout << setw(37) << "" << "Your balance is : " << CurrentClient.AccountBalance << endl;

		_PerformQuickWithdrawMenue(_ReadQuickWithdrawMenueOption());
		
	}
};

