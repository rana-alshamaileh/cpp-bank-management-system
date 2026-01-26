#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsString.h"
#include"clsInputValidate.h"

using namespace std;

class clsUpdateCurrencyRateScreen : protected clsScreen
{

	static void _PrintCurrencyInfo(clsCurrency Currency)
	{
		cout << endl << "Currency Card:" << endl;
		cout << "_________________________________" << endl;
		cout << "Country  :  " << Currency.Country() << endl;
		cout << "Code     :  " << Currency.CurrencyCode() << endl;
		cout << "Name     :  " << Currency.CurrencyName() << endl;
		cout << "Rate(1$) :  " << Currency.Rate() << endl;
		cout << "_________________________________" << endl;
	}

	static float _ReadRate()
	{
		
		cout << "Enter New Rate: ";
		float NewRate = clsInputValidate::ReadFloatNumber();
		return NewRate;
	}

public:
	static void UpdateCurrencyScreen()
	{
		_DrawScreenHeader("  Update Currency Screen");

		cout << endl << "Please Enter Currency Code: ";
		string Code = clsString::UpperAllString(clsInputValidate::ReadString());
		clsCurrency Currency = clsCurrency::FindByCode(Code);
		if (!Currency.IsEmpty())
		{
			cout << "\nCurrency Found :)\n";
			_PrintCurrencyInfo(Currency);
		}
		else
		{
			cout << "Currency Was Not Found\n";
		}
		cout << endl << "Are you sure you want to update the rate of this Currency? y/n? ";
		char Answer = 'n';
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			cout << endl << endl << "Update Currency Rate" << endl;
			cout << "_________________________________" << endl;
			Currency.UpdateRate(_ReadRate());
			cout << "\nCurrency Rate Updated Successfully :)";
			_PrintCurrencyInfo(Currency);
		}
		else
			cout << "\nThe operation has been cancelled";
	}
};

