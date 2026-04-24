#pragma once
#include <iostream>
#include "clsDate.h"

using namespace std;

class clsScreen
{
protected :
	static void _DrawScreenHeader(string Title, string SubTitle = "")
	{
		cout << "\t\t\t\t\t ______________________________________\n\n";
		cout << "\t\t\t\t\t" << Title;

		if (SubTitle != "")
		{
			cout << "\n\t\t\t\t\t" << SubTitle;
		}

		cout << "\n\n\t\t\t\t\t ____________________________________\n\n";

		cout << "\t\t\t\t\tDate : "  << clsDate::GetSystemDateTimeString() << endl << endl;
	}

};

