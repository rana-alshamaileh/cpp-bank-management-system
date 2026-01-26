#pragma once
#include<iostream>
#include<vector>
#include<iomanip>
#include"clsCurrency.h"
#include"clsScreen.h"

using namespace std;

class clsCurrenciesListScreen : protected clsScreen
{
	static void _PrintCurrenciesRecord(clsCurrency Currency)
	{
		cout << setw(8) << left << "" << "| " << setw(27) << left << Currency.Country();
		cout << "| " << setw(10) << left << Currency.CurrencyCode();
		cout << "| " << setw(40) << left << Currency.CurrencyName();
		cout << "| " << setw(12) << left << Currency.Rate();
	}

public:
	static void ShowCurrenciesList()
	{
		vector<clsCurrency>vCurrenciesList = clsCurrency::GetCurrenciesList();
		string Titel = "Currencies List Screen";
		string SubTitle = "    (" + to_string(vCurrenciesList.size()) + ") Currency";
		_DrawScreenHeader(Titel, SubTitle);
		
		cout<<endl << endl;
		cout << setw(8) << left << "" << "\n\t------------------------------------------------------------";
		cout << "-------------------------------------------" << endl;
		cout << setw(8) << left << "" << "| " << setw(27) << left << "Country";
		cout << "| " << setw(10) << left << "Code";
		cout << "| " << setw(40) << left << "Name";
		cout << "| " << setw(12) << left << "Rate/ 1($)";

		cout << setw(8) << left << "" << "\n\t------------------------------------------------------------";
		cout << "-------------------------------------------" << endl;

		if (vCurrenciesList.size() == 0)
		{
			cout << "\t\t\t\tNo Currencies Availabel In The System !";
		}

		for (clsCurrency& C : vCurrenciesList)
		{
			_PrintCurrenciesRecord(C);
			cout << endl;
		}
	}
};

