#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include "clsMainScreen.h"
#include"clsDepositScreen.h"
#include"clsWithdrawScreen.h"
#include"clsTotalBalancesScreen.h"
#include"clsTransferScreen.h"
#include"clsTransferLogRegesterScreen.h"

using namespace std;

class clsTransactionsScreen:protected clsScreen
{
	enum enTransactionMenueOption
	{
		eDeposit=1, eWithdraw=2,
		eToatlBalances=3, eTransfer = 4,
		eTransferLog = 5, eMainMenue = 6
	};

	short static _ReadTransactionMenueOption()
	{
		cout << setw(37) << left << "" << "Choose what do you want to do ? [1 to 6] ? ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1,6,"Enter number between [1 to 6] ? ");
		return Choice;
	}

	void static _GoBackToTransactionMenue()
	{
		cout << "\t\tPress any key to go back ...\n";
		system("pause>0");
		ShowTransactionsMenue();
	}

	void static _ShowDepositScreen()
	{
		//cout << "Deposit Screen Will Be Here\n";
	
		clsDepositScreen::ShowDepsitScreen();
	}

	void static _ShowWithdrawScreen()
	{
		//cout << "Withdraw Screen Will Be Here\n";

		clsWithdrawScreen::ShowWithdrawScreen();
	}

	void static _ShowTotalBalancesScreen()
	{
		//cout << "Total Balances Screen Will Be Here\n";
	
		clsTotalBalancesScreen::ShowTotalBalances();
	}

	void static _ShowTransferScreen()
	{
		//cout << "Tranfer Screen Will Be Here ...\n";

		clsTransferScreen::ShowTransferScreen();
	}

	void static _ShowTransferLogRegesterScreen()
	{
		//cout << "Tranfer Screen Logs Will Be Here ...\n";

		clsTransferLogRegesterScreen::ShowTransferLogRegesterScreen();
	}

	void static _PerformTransactionMenueOption(enTransactionMenueOption Option)
	{
		switch (Option)
		{
		case enTransactionMenueOption::eDeposit:
		{
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionMenue();
			break;
		}

		case enTransactionMenueOption::eWithdraw:
		{
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionMenue();
			break;
		}

		case enTransactionMenueOption::eToatlBalances:
		{
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionMenue();
			break;
		}

		case enTransactionMenueOption::eTransfer:
		{
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionMenue();
			break;
		}

		case enTransactionMenueOption::eTransferLog:
		{
			system("cls");
			_ShowTransferLogRegesterScreen();
			_GoBackToTransactionMenue();
			break;
		}

		case enTransactionMenueOption::eMainMenue:
		{

		}
			// Do nothing :) :) 
		}
	}

public:
	void static ShowTransactionsMenue()
	{

		if (!ChechAccessRight(clsUser::pTranactions))
		{
			return;
		}

		system("cls");
		_DrawScreenHeader("Transactions Screen");
		cout << "\n";
		cout << setw(37) << left << "" << "==========================================\n";
		cout << setw(37) << left << "" << "\t\tTransactions Menu\n";
		cout << setw(37) << left << "" << "==========================================\n";
		cout << setw(37) << left << "" << "[1] Deposit\n";
		cout << setw(37) << left << "" << "[2] Withdraw\n";
		cout << setw(37) << left << "" << "[3] Total Balances\n";
		cout << setw(37) << left << "" << "[4] Transfer\n";
		cout << setw(37) << left << "" << "[5] Transfer Log\n";
		cout << setw(37) << left << "" << "[6] Main Menue\n";
		cout << setw(37) << left << "" << "==========================================\n";
		_PerformTransactionMenueOption((enTransactionMenueOption)_ReadTransactionMenueOption());
	}
};

