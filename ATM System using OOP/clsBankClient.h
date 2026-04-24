#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsUtil.h"

using namespace std;

class clsBankClient : public clsPerson
{
private :
	
	enum enMode {EmptyMode = 0 , UdateMode = 1 };
	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;

	static clsBankClient _ConvertLineToClientObject(string DataLine , string Seperator = "#//#")
	{
		vector <string> vClientDataRecord;
		vClientDataRecord = clsString::Split(DataLine, Seperator);

		return clsBankClient(enMode::UdateMode, vClientDataRecord[0], vClientDataRecord[1], vClientDataRecord[2]
			, vClientDataRecord[3], vClientDataRecord[4],clsUtil::DecryptText( vClientDataRecord[5]), stof(vClientDataRecord[6]));
	}

	string _ConvertClientObjectToLine(clsBankClient Client , string Seperator ="#//#")
	{
		string stClientDataRecord = "";

		stClientDataRecord += Client.FirstName + Seperator;
		stClientDataRecord += Client.LastName + Seperator;
		stClientDataRecord += Client.Email + Seperator;
		stClientDataRecord += Client.Phone + Seperator;
		stClientDataRecord += Client.AccountNumber() + Seperator;
		stClientDataRecord += clsUtil::EncryptText(Client.PinCode) + Seperator;
		stClientDataRecord += to_string(Client.AccountBalance) ;

		return stClientDataRecord;
	}

	vector <clsBankClient > _LoadClientsDataFromFile()
	{
		vector <clsBankClient> vClients;

		ifstream File("Clients.txt");

		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				vClients.push_back(Client);
			}

			File.close();
		}

		return vClients;
	}

	void _SaveClientsDataToFile(vector <clsBankClient> vClients)
	{
		ofstream File("Clients.txt");

		string DataLine;

		if (File.is_open())
		{
			for (clsBankClient& Client : vClients)
			{
				DataLine = _ConvertClientObjectToLine(Client);
				File << DataLine << endl;
			}

			File.close();
		}

	}

	void _Update()
	{
		vector <clsBankClient > vClients = _LoadClientsDataFromFile();

		for (clsBankClient& Client : vClients)
		{
			if (Client.AccountNumber() == AccountNumber())
			{
				Client = *this;
				break;
			}
		}

		_SaveClientsDataToFile(vClients);
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

public:
	clsBankClient(enMode Mode , string FirstName, string LastName, string Email, string Phone
		, string AccountNumber, string PinCode, float AccountBalance)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;

	}

	string AccountNumber()
	{
		return _AccountNumber;
	}

	void SetPinCode(string PinCode )
	{
		_PinCode = PinCode;
	}

	string GetPinCode()
	{
		return _PinCode;
	}

	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance()
	{
		return _AccountBalance;
	}
	__declspec(property (get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	static clsBankClient Find(string AccountNumber)
	{
		ifstream File("Clients.txt");
		
		if (File.is_open())
		{
			string Line;
			
			while (getline(File, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);

				if (Client.AccountNumber() == AccountNumber)
				{
					File.close();
					return Client;
				}
			}

			File.close();
		}

		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccountNumber , string PinCode)
	{
		ifstream File("Clients.txt");

		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);

				if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode )
				{
					File.close();
					return Client;
				}
			}

			File.close();
		}

		return _GetEmptyClientObject();
	}

	static bool DoesClientExist(string AccountNumber, string PinCode)
	{
		clsBankClient Client = clsBankClient::Find(AccountNumber, PinCode);

		return (!Client.IsEmpty());

	}

	bool Deposit(float Amount)
	{
		if (Amount < 0)
			return false;

		_AccountBalance += Amount;
		Save();
		return true;
	}

	bool Withdraw(float Amount)
	{
		if (Amount > _AccountBalance)
			return false;

		if (Amount < 0)
			return false;

		_AccountBalance -= Amount;
		Save();
		return true;

	}

	bool transferTo(clsBankClient ToClient, float Amount)
	{
		if (!Withdraw(Amount))
			return false;

		Withdraw(Amount);
		ToClient.Deposit(Amount);

		return true;
	}

	enum enSaveResults { svSucceed = 1, svFaild = 2 } ;

	enSaveResults Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			return svFaild;
			break;
		}

		case enMode::UdateMode:
		{
			_Update();
			return svSucceed;
			break;
		}
		}
	}

};

