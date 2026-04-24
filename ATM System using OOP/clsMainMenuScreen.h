#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsQuickWithdrawScreen.h"
#include "clsNormalWithdrawScreen.h"
#include "clsDepositScreen.h"
#include "clsCheckBalanceScreen.h"
#include "clsUdateInfoScreen.h"

using namespace std;

class clsMainMenuScreen : protected clsScreen
{
private :
	enum enMainMenueOptions {eQuickWithdraw = 1 , eNormalWithdraw = 2 , eDeposit = 3 
	                        , eCheckBalance = 4 , eUpdateInfo = 5 , eLogout = 6};

	static short _ReadMainMenueOption()
	{
		cout << setw(37) << "" << "Choose what do you want to do [1 to 6] ? ";
		short Choice = clsInputValidate::ReadNumberBetween <short> (1, 6, "\nEnter a number between 1 and 6 : ");

		return Choice;
	}

	static void _GoBackToMainMenue()
	{
		cout << "\n\nPress any key to go back to main menue...";
		system("pause>0");
		ShowMainMenuScreen();

	}

	static void _ShowQuickWithdrawScreen()
	{
		//cout << "Quick withdraw screen will be here .";
		clsQuickWithdrawScreen::ShowQuickWithdrawMenueScreen();
	}

	static void _ShowNormalWithdrawScreen()
	{
		//cout << "Normal withdraw screen will be here .";
		clsNormalWithdrawScreen::ShowNormalWithdrawScreen();

	}

	static void _ShowDepositScreen()
	{
		//cout << "Deposit screen will be here .";
		clsDepositScreen::ShowDepositScreen();
	}

	static void _ShowCheckBalanceScreen()
	{
		//cout << "Check balance screen will be here .";
		clsCheckBalanceScreen::ShowCheckBalnceScreen();

	}

	static void _ShowUpdateInfoScreen()
	{
		//cout << "Update info screen will be here .";
		clsUdateInfoScreen::ShowUdateInfoScreen();

	}

	static void _PerformMainMenueOption (enMainMenueOptions MainMenueOption)
	{
		switch (MainMenueOption)
		{
		case enMainMenueOptions::eQuickWithdraw:
		{
			system("cls");
			_ShowQuickWithdrawScreen();
			_GoBackToMainMenue();
			break;
		}

		case enMainMenueOptions::eNormalWithdraw:
		{
			system("cls");
			_ShowNormalWithdrawScreen();
			_GoBackToMainMenue();
			break;
		}

		case enMainMenueOptions::eDeposit:
		{
			system("cls");
			_ShowDepositScreen();
			_GoBackToMainMenue();
			break;
		}

		case enMainMenueOptions::eCheckBalance:
		{
			system("cls");
			_ShowCheckBalanceScreen();
			_GoBackToMainMenue();
			break;
		}

		case enMainMenueOptions::eUpdateInfo:
		{
			system("cls");
			_ShowUpdateInfoScreen();
			_GoBackToMainMenue();
			break;
		}

		case enMainMenueOptions::eLogout:
		{

		}

		}
	}

public :
	static void ShowMainMenuScreen()
	{
		system("cls");
		_DrawScreenHeader("\t ATM Main Screen");

		cout << setw(37) << "" << "===========================================\n";
		cout << setw(37) << "" << "\t\tATM Main Menue \n";
		cout << setw(37) << "" << "===========================================\n";
		cout << setw(37) << "" << "\t[1] Quick withdraw .\n";
		cout << setw(37) << "" << "\t[2] Normal withdraw .\n";
		cout << setw(37) << "" << "\t[3] Deposit .\n";
		cout << setw(37) << "" << "\t[4] Check Balance .\n";
		cout << setw(37) << "" << "\t[5] Update info .\n";
		cout << setw(37) << "" << "\t[6] Logout .\n";
		cout << setw(37) << "" << "===========================================\n";

		_PerformMainMenueOption((enMainMenueOptions)_ReadMainMenueOption());
	}
};

