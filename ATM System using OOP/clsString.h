#pragma once
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class clsString
{
private :
	string _Value;

public :
	clsString()
	{
		_Value = "";
	}

	clsString(string Value)
	{
		_Value = Value;
	}

	void SetValue(string Value)
	{
		_Value = Value;
	}

	string GetValue()
	{
		return _Value;
	}

	__declspec(property(get = GetValue, put = SetValue)) string Value;

	static short Length(string S1)
	{
		return S1.length();
	}

	short Length()
	{
		return _Value.length();
	}

	static void FirstLettersEachWords(string S1)
	{
		bool IsFirstLetter = true;
		for (int i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && IsFirstLetter)
			{
				cout << S1[i] << endl;
			}

			IsFirstLetter = (S1[i] == ' ') ? true : false;
		}
	}

	void FirstLettersEachWords()
	{
		FirstLettersEachWords(_Value);
	}

	static string UpperFirstLettersEachWords(string S1)
	{
		bool IsFirstLetter = true;
		for (int i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && IsFirstLetter)
			{
				S1[i] = toupper(S1[i]);
			}

			IsFirstLetter = (S1[i] == ' ') ? true : false;
		}

		return S1;
	}

	void UpperFirstLettersEachWords()
	{
		// no need to return value , this function will directly update object 
		_Value =  UpperFirstLettersEachWords(_Value);
	}

	static string LowerFirstLettersEachWords(string S1)
	{
		bool IsFirstLetter = true;
		for (int i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && IsFirstLetter)
			{
				S1[i] = tolower(S1[i]);
			}

			IsFirstLetter = (S1[i] == ' ' ? true : false);
		}

		return S1;
	}

	void  LowerFirstLettersEachWords()
	{
		_Value =  LowerFirstLettersEachWords(_Value);
	}

	static string UpperAllString(string S1)
	{
		for (int i = 0; i < S1.length(); i++)
		{
			S1[i] = toupper(S1[i]);

		}
		return S1;
	}

	void UpperAllString()
	{
		_Value =    UpperAllString(_Value);
	}

	static string LowerAllString(string S1)
	{
		for (int i = 0; i < S1.length(); i++)
		{
			S1[i] = tolower(S1[i]);

		}
		return S1;
	}

	void  LowerAllString()
	{
		_Value =  LowerAllString(_Value);
	}

	static char InvertLetterCase(char Char1)
	{
		return isupper(Char1) ? tolower(Char1) : toupper(Char1);

	}

	static string InvertAllStringLetterCase(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = InvertLetterCase(S1[i]);
		}

		return S1;
	}

	void InvertAllStringLetterCase()
	{
		_Value = InvertAllStringLetterCase(_Value);
	}

	enum enWhatToCount { CapitalLetters = 0, SmallLetters = 1, All = 3 };

	static short CountLetters(string S1, enWhatToCount WhatToCount = enWhatToCount::All)
	{
		if (WhatToCount == enWhatToCount::All)
			return S1.length();

		short Counter = 0;

		for (short i = 0; i < S1.length(); i++)
		{
			if (isupper(S1[i]) && WhatToCount == enWhatToCount::CapitalLetters)
				Counter++;

			else if (islower(S1[i]) && WhatToCount == enWhatToCount::SmallLetters)
				Counter++;
		}

		return Counter;
	}

	short CountLetters(enWhatToCount WhatToCount = enWhatToCount::All)
	{
		return CountLetters(_Value, WhatToCount);
	}

	static short CountCapitalLetters(string S1)
	{
		short Counter = 0;

		for (short i = 0; i < S1.length(); i++)
		{
			if (isupper(S1[i]))
				Counter++;
		}
		return Counter;
	}

	short CountCapitalLetters()
	{
		return CountCapitalLetters(_Value);
	}

	static short CountSmalllLetters(string S1)
	{
		short Counter = 0;

		for (short i = 0; i < S1.length(); i++)
		{
			if (islower(S1[i]))
				Counter++;
		}
		return Counter;
	}

	short CountSmalllLetters()
	{
		return  CountSmalllLetters(_Value);
	}

	static short CountSpacificLetter(string S1, char Letter, bool MatchCase = true)
	{
		short Counter = 0;

		for (short i = 0; i < S1.length(); i++)
		{
			if (MatchCase)
			{
				if (S1[i] == Letter)
					Counter++;
			}
			else
			{
				if (tolower(S1[i]) == tolower(Letter))
					Counter++;
			}

		}
		return Counter;
	}

	short CountSpacificLetter(char Letter , bool MatchCase = true)
	{
		return CountSpacificLetter(_Value, Letter , MatchCase);
	}

	static bool IsVowel(char Ch1)
	{
		Ch1 = tolower(Ch1);

		return ((Ch1 == 'a') || (Ch1 == 'e') || (Ch1 == 'o') || (Ch1 == 'u') || (Ch1 == 'i'));
	}

	static short CountVowels(string S1)
	{
		short Counter = 0;

		for (short i = 0; i < S1.length(); i++)
		{
			if (IsVowel(S1[i]))
			{
				Counter++;
			}
		}
		return Counter;
	}

	short CountVowels()
	{
		return CountVowels(_Value);
	}

	static void PrintVowelLettersInString(string S1)
	{
		cout << "\n\nvowels in string are : ";
		for (short i = 0; i < S1.length(); i++)
		{
			if (IsVowel(S1[i]))
			{
				cout << S1[i] << "    ";
			}
		}
	}

	void PrintVowelLettersInString()
	{
		PrintVowelLettersInString(_Value);
	}

	static void PrintEachWordsInString(string S1)
	{
		string delim = " "; // delimiter 
		cout << "Your string words are : \n\n";
		short pos = 0;
		string sWord; // define a string varaible 

		// use find function to get position of delimiter
		while ((pos = S1.find(delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos); // stord word 
			if (sWord != "")
			{
				cout << sWord << endl;
			}

			S1.erase(0, pos + delim.length()); // erase () until position and move to next word 
		}

		if (S1 != "")
		{
			cout << S1 << endl; // it print last word of string 
		}
	}

	void PrintEachWordsInString()
	{
		PrintEachWordsInString(_Value);
	}

	static short CountWords(string S1)
	{
		short Counter = 0; // delimiter
		string delim = " ";
		short pos = 0;
		string sWord; // define a string variable 

		// use find function to find position of delimiter 
		while ((pos = S1.find(delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos); // store the word 

			if (sWord != "")
			{
				Counter++;
			}

			// erase () until position and move to the next word 
			S1.erase(0, pos + delim.length());
		}

		if (S1 != "")
		{
			Counter++; // it counts the last word of the string 
		}

		return Counter;
	}

	short CountWords()
	{
		return CountWords(_Value);
	}

	static vector <string> Split(string S1, string delim)
	{
		vector <string> vString;
		string sWord; // define a string variable 
		short pos = 0;

		// use find function to position of delimiter 
		while ((pos = S1.find(delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos); // store the word 
			if (sWord != "")
			{
				vString.push_back(sWord);
			}
			//erase () until position and move to next word 
			S1.erase(0, pos + delim.length());
		}

		if (S1 != "")
		{
			vString.push_back(S1); // it adds the last word of string
		}

		return vString;
	}

	vector <string> Split(string delim )
	{
		return Split(_Value , delim );
	}

	static string TirmLeft(string S1)
	{

		for (short i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ')
			{
				return S1.substr(i, S1.length() - i);
			}
		}

		return "";
	}

	void TirmLeft()
	{
		_Value =  TirmLeft(_Value);
	}

	static string TirmRight(string S1)
	{

		for (short i = S1.length() - 1; i >= 0; i--)
		{
			if (S1[i] != ' ')
			{
				return S1.substr(0, i + 1);
			}
		}

		return "";
	}

	void TirmRight()
	{
		_Value =  TirmRight(_Value);
	}

	static string Tirm(string S1)
	{
		return (TirmLeft(TirmRight(S1)));
	}

	void Tirm()
	{
		_Value =  Tirm(_Value);
	}

	static string JoinString(vector <string> vStrin, string delim)
	{
		string S1 = "";

		for (string& S : vStrin)
		{
			S1 = S1 + S + delim;

		}

		return S1.substr(0, S1.length() - delim.length());
	}

	static string JoinString(string arrString[], int arrlength, string delim)
	{
		string S1 = "";

		for (short i = 0; i < arrlength; i++)
		{
			S1 = S1 + arrString[i] + delim;
		}

		return S1.substr(0, S1.length() - delim.length());

	}

	static string ReverseWords(string S1)
	{
		vector <string> vString;
		string S2;

		vString = Split(S1, " ");

		vector <string>::iterator itr = vString.end();

		while (itr != vString.begin())
		{
			--itr;
			S2 += *itr + " ";
		}
		S2.substr(0, S2.length() - 1);

		return S2;
	}

	void  ReverseWords()
	{
		_Value =   ReverseWords(_Value);
	}

	static string ReplaceWord(string S1, string StringToReplace, string ReplaceTo)
	{
		short pos = S1.find(StringToReplace);

		while (pos != std::string::npos)
		{
			S1.replace(pos, StringToReplace.length(), ReplaceTo);
			pos = S1.find(StringToReplace); // find next word 
		}

		return S1;
	}

	void ReplaceWord(string StringToReplace, string ReplaceTo)
	{
		_Value =  ReplaceWord(_Value,  StringToReplace,  ReplaceTo);
	}

	static string RemovedPauncutions(string S1)
	{
		string S2 = "";

		for (short i = 0; i < S1.length(); i++)
		{
			if (!ispunct(S1[i]))
			{
				S2 += S1[i];
			}
		}

		return S2;
	}

	void RemovedPauncutions()
	{
		_Value =   RemovedPauncutions(_Value);
	}

};