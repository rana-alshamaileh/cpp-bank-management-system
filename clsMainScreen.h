#pragma once
#include <iostream>
#include<iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsClientListScreen.h"
#include"clsAddNewClientScreen.h"
#include"claDeleteClientScreen.h"
#include"clsUpdateClientScreen.h"
#include"clsFindClientScreen.h"
#include"clsTransactionsScreen.h"
#include"clsManageUsersScreen.h"
#include"clsLogInRegesterScreen.h"
#include"clsCurrencyExchangeMainScreen.h"
#include"Global.h"

using namespace std;

class clsMainScreen:protected clsScreen
{
	enum enMainMenueOptions {
		eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
		eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
		eManageUsers = 7, LogInRegester = 8 ,
		eCurrencyExchange = 9, eExit = 10
	};

	static  void _GoBackToMainMenue()
	{
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";
		system("pause>0");
		ShowMainMenue();
	}

	static short _ReadMainMenueOption()
	{
		cout<<setw(37)<<left<<"" << "Choose what do you want to do [1 to 10] ? ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1,10,"Enter number between [1 to 10] : ");
		return Choice;
	}

	static void _ShowAllClientsScreen()
	{
		//cout << "\nClient List Screen Will be here...\n";

		clsClientListScreen:: ShowClientListScreen();
	}

	static void _ShowAddNewClientsScreen()
	{
		//cout << "\nAdd New Client Screen Will be here...\n";

		clsAddNewClientScreen::ShowAddNewClientScreen();
	}

	static void _ShowDeleteClientScreen()
	{
		//cout << "\nDelete Client Screen Will be here...\n";

		claDeleteClientScreen::ShowDeleteClientScreen(); 
	}

	static void _ShowUpdateClientScreen()
	{
		//cout << "\nUpdate Client Screen Will be here...\n";

		clsUpdateClientScreen::ShowUpdateClientScreen();
	}

	static void _ShowFindClientScreen()
	{
		//cout << "\nFind Client Screen Will be here...\n";

		clsFindClientScreen::ShowFindClientScreen();
	}

	static void _ShowTransactionsMenue()
	{
		//cout << "\nTransactions Menue Will be here...\n";

		clsTransactionsScreen::ShowTransactionsMenue();
	}

	static void _ShowManageUsersMenue()
	{
		//cout << "\nUsers Menue Will be here...\n";

		clsManageUsersScreen::ShowManageUsersMenue();

	}

	static void _ShowLogInRegesterScreen()
	{
		//cout << "\nLogin Regester Screen Will Be Here...\n";

		clsLogInRegesterScreen::ShowLogInRegesterScreen();
	}

	/*static void _ShowEndScreen()
	{
		cout << "\nEnd Screen Will be here...\n";

	}*/

	static void _Logout()
	{
		CurrentUser = clsUser::Find("", "");

		//then it will go back to main function
		// "" "" return empty (ensuer it:))
	}

	static void _ShowCurrencyExchangeMainScreen()
	{
		//cout << "Will Be Here...\n";

		clsCurrencyExchangeMainScreen::ShowCurrencyExchangeMainScreen();
	}

	void static _PerformMainMenue(enMainMenueOptions Option)
	{
		switch (Option)
		{
		case enMainMenueOptions::eListClients:
			system("cls");
			_ShowAllClientsScreen();
			_GoBackToMainMenue();
			break;

		case enMainMenueOptions::eAddNewClient:
			system("cls");
			_ShowAddNewClientsScreen();
			_GoBackToMainMenue();
			break;

		case enMainMenueOptions::eDeleteClient:
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMenue();
			break;

		case enMainMenueOptions::eUpdateClient:
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMenue();
			break;

		case enMainMenueOptions::eFindClient:
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenue();
			break;

		case enMainMenueOptions::eShowTransactionsMenue:
			system("cls");
			_ShowTransactionsMenue();
			_GoBackToMainMenue();
			break;
	
		case enMainMenueOptions::eManageUsers:
			system("cls");
			_ShowManageUsersMenue();
			_GoBackToMainMenue();
			break;

		case enMainMenueOptions::LogInRegester:
			system("cls");
			_ShowLogInRegesterScreen();
			_GoBackToMainMenue();
			break;

		case enMainMenueOptions::eCurrencyExchange:
			system("cls");
			_ShowCurrencyExchangeMainScreen();
			_GoBackToMainMenue();
			break;

		case enMainMenueOptions::eExit:
			system("cls");
			_Logout();
			break;
		}
	}
public:
	static void ShowMainMenue()
	{
		system("cls");
		_DrawScreenHeader("\tMain Screen");
		cout << setw(37) << left << "" << "============================================\n";
		cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
		cout << setw(37) << left << "" << "============================================\n";
		cout << setw(37) << left << "" << "[1] Show Client List\n";
		cout << setw(37) << left << "" << "[2] Add New Client\n";
		cout << setw(37) << left << "" << "[3] Delete Client\n";
		cout << setw(37) << left << "" << "[4] Update Client Info\n";
		cout << setw(37) << left << "" << "[5] Find User\n";
		cout << setw(37) << left << "" << "[6] Transactions\n";
		cout << setw(37) << left << "" << "[7] Manage Users\n";
		cout << setw(37) << left << "" << "[8] Login Regester\n";
		cout << setw(37) << left << "" << "[9] Currency Exchange\n";
		cout << setw(37) << left << "" << "[10] Logout\n";
		cout << setw(36) << left << "" << "============================================\n";
		_PerformMainMenue((enMainMenueOptions)_ReadMainMenueOption());
	}
};

