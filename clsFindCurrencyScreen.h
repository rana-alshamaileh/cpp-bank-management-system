#pragma once
#include<iostream>
#include"clsCurrency.h"
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsString.h"

using namespace std;

class clsFindCurrencyScreen : protected clsScreen
{

	static void _PrintCurrencyInfo(clsCurrency Currency)
	{
		cout << endl<<"Currency Card:"<<endl;
		cout << "_________________________________" << endl;
		cout << "Country  :  " << Currency.Country() << endl;
		cout << "Code     :  " << Currency.CurrencyCode() << endl;
		cout << "Name     :  " << Currency.CurrencyName() << endl;
		cout << "Rate(1$) :  " << Currency.Rate() << endl;
		cout << "_________________________________" << endl;
	}

public:
	static void ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("Find Currency Screen");
		cout << endl << "Find By: [1] Code or [2] Country ? ";
		short Answer = clsInputValidate::ReadShortNumberBetween(1,2,"Invalide input, Enter [1] or [2]: ");

		if (Answer == 1)
		{
			cout<<endl<< "Please Enter Currency Code: ";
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
			
		}

		if (Answer == 2)
		{
			cout << endl << "Please Enter Country Name: ";
			string Country = clsString::UpperAllString(clsInputValidate::ReadString());
			clsCurrency Currency = clsCurrency::FindByCountry(Country);

			if (!Currency.IsEmpty())
			{
				cout << "\nCurrency Found :)\n";
				_PrintCurrencyInfo(Currency);
			}
			else
			{
				cout << "Currency Was Not Found\n";
			}
			
		}
	}
};

