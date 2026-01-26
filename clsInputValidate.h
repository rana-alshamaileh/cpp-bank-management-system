#pragma once
#include<iostream>
#include"clsDate.h"
#include "clsString.h"
using namespace std;
class clsInputValidate
{

public:

	static bool IsNumberBetween(short Number, short From, short To)
	{
		return (From <= Number && Number <= To);
	}

	static bool IsNumberBetween(int Number, int From, int To)
	{
		return (From <= Number && Number <= To);
	}

	static bool IsNumberBetween(double Number, double From, double To)
	{
		return (From <= Number && Number <= To);
	}

	static bool IsNumberBetween(float Number, float From, float To)
	{
		return (From <= Number && Number <= To);
	}

	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{
		if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			&&
			(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			)
		{
			return true;
		}
		if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			&&
			(clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			)
		{
			return true;
		}

		return false;
	}

	static short ReadShortNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		int Number = 0;
		cin >> Number;
		while (cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			cout << ErrorMessage;
			cin >> Number;
		}
		return Number;
	}

	static int ReadIntNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		int Number = 0;
		cin >> Number;
		while (cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
			cout << ErrorMessage;
			cin >> Number;
		}
		return Number;
	}

	static double ReadDblNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		double Number = 0;
		cin >> Number;
		while (cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			cout << ErrorMessage;
			cin >> Number;
		}
		return Number;
	}

	static float ReadFloatNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		float Number = 0;
		cin >> Number;
		while (cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			cout << ErrorMessage;
			cin >> Number;
		}
		return Number;
	}

	static string ReadString()
	{
		string Line = " ";
		getline(cin >> ws, Line);
		return Line;
	}

	static short ReadShortNumberBetween(short From, short To, string Message)
	{
		short Number = ReadShortNumber();
		while (!IsNumberBetween(Number, From, To))
		{
			cout << Message;
			Number = ReadIntNumber();
		}
		return Number;
	}

	static int ReadIntNumberBetween(int From, int To, string Message)
	{
		int Number = ReadIntNumber();
		while (!IsNumberBetween(Number, From, To))
		{
			cout << Message;
			Number=ReadIntNumber();
		}
		return Number;
	}

	static double ReadDblNumberBetween(double From, double To, string Message)
	{
		double Number = ReadDblNumber();
		while (!IsNumberBetween(Number, From, To))
		{
			cout << Message;
		    Number=ReadDblNumber();
		}
		return Number;
	}

	static bool IsValideDate(clsDate Date)
	{
		return clsDate::IsValidDate(Date);
	}
	
	
};

