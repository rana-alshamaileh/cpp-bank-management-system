#pragma once
#include <iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include "clsCurrenciesListScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsUpdateCurrencyRateScreen.h"
#include"clsCurrencyCalculatorScreen.h"

using namespace std;

class clsCurrencyExchangeMainScreen : protected clsScreen
{

	enum enCurrencyExchangeOption
	{
		eList = 1, eFind = 2, eUpdate = 3,
		eCurrencyCalculator = 4, eMainMenu = 5
	};

	static short _ReadCurrencyExchangeOption()
	{
		cout << setw(37) << left<<"" << "Choose what do you want to do? [1,5]? ";
		short Option = clsInputValidate::ReadShortNumberBetween(1, 5, "Enter number between [1 to 5] : ");
		return Option;
	}
	
	static void _GoBackToCurrencyMenue()
	{
		cout<<setw(37)<<left<<"" << "\nPress any key to go back to Currencies Menue...\n";
		system("pause>0");
		ShowCurrencyExchangeMainScreen();
	}

	static void _ShowCurrencyListScreen()
	{
		//cout << "\nCurrency List Will Be Here ...\n";

		clsCurrenciesListScreen::ShowCurrenciesList();
	}


	static void _ShowFindCurrencyScreen()
	{
		//cout << "\n Find Currency Screen Will Be Here ...\n";
	
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
	}

	static void _ShowUpdateCurrencyRateScreen()
	{
		//cout << "\n Update Currency Screen Will Be Here ...\n";
	
		clsUpdateCurrencyRateScreen::UpdateCurrencyScreen();
	}


	static void _ShowCurrencyCalculatorScreen()
	{
		//cout << "\n Currency Calculator Screen Will Be Here ...\n";
	
		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}

	static void _PerforCurrencyExchangeMenue(enCurrencyExchangeOption Option)
	{
		switch (Option)
		{
		case enCurrencyExchangeOption::eList:
		{
			system("cls");
			_ShowCurrencyListScreen();
			_GoBackToCurrencyMenue();
			break;
		}

		case enCurrencyExchangeOption::eFind:
		{
			system("cls");
			_ShowFindCurrencyScreen();
			_GoBackToCurrencyMenue();
			break;
		}

		case enCurrencyExchangeOption::eUpdate:
		{
			system("cls");
			_ShowUpdateCurrencyRateScreen();
			_GoBackToCurrencyMenue();
			break;
		}

		case enCurrencyExchangeOption::eCurrencyCalculator:
		{
			system("cls");
			_ShowCurrencyCalculatorScreen();
			_GoBackToCurrencyMenue();
			break;
		}

		case enCurrencyExchangeOption::eMainMenu:
		{}
		}

		
		
	}

public:

	static void ShowCurrencyExchangeMainScreen()
	{
		system("cls");
		_DrawScreenHeader("Currency Exchange Screen");
		cout << endl;
		cout<<setw(37)<<left<<"" << "==============================================\n";
		cout << setw(37) << left << "" << "\t\tCurrency Exchange Menue\n";
		cout << setw(37) << left << "" << "==============================================\n";
		cout << setw(37) << left << "" << "[1] List Currencies.\n";
		cout << setw(37) << left << "" << "[2] Find Currency.\n";
		cout << setw(37) << left << "" << "[3] Update Rate.\n";
		cout << setw(37) << left << "" << "[4] Currency Calculator.\n";
		cout << setw(37) << left << "" << "[5] Main Menue.\n";
		cout << setw(37) << left << "" << "==============================================\n";
		_PerforCurrencyExchangeMenue((enCurrencyExchangeOption)_ReadCurrencyExchangeOption());

	}
};

