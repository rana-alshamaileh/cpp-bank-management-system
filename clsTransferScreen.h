#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsInputValidate.h"
#include"Global.h"

using namespace std;

class clsTransferScreen : protected clsScreen
{

	static void _PrintClientInfo(clsBankClient Client)
	{
		cout << "\nUser Card:";
		cout << "\n__________________________";
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n__________________________\n";
	}

public:
	static void ShowTransferScreen()
	{
		_DrawScreenHeader("Transfer Screen");

		cout << "Please Enter Account Number To Transfer From: ";
		string AccFrom = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AccFrom))
		{
			cout << "Client is not found, choose another one: ";
			cin >> AccFrom;
		}
		clsBankClient Client1 = clsBankClient::Find(AccFrom);
		_PrintClientInfo(Client1);

		cout<<endl << "Please Enter Account Number To Transfer To: ";
		string AccTo = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AccTo))
		{
			cout << "Client is not found, choose another one: ";
			cin >> AccTo;
		}
		clsBankClient Client2 = clsBankClient::Find(AccTo);
		_PrintClientInfo(Client2);

		cout << endl << "Enter Transfer Amount: ";
		float Amount = clsInputValidate::ReadFloatNumber();
		while (Amount > Client1.AccountBalance)
		{
			cout << "Amount Exceeds the available Balance, Enter another Amount: ";
			cin >> Amount;
		}
		cout << endl << "Are you sure you want to perform this opration? y/n? ";
		char Answer = 'y';
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{
			Client1.Withdraw(Amount);
			Client2.Deposit(Amount);
			cout << endl << "Transfer done successfully :)"<<endl;
			clsBankClient::TransferLogRegester(Client1, Client2, Amount, CurrentUser.UserName);
			_PrintClientInfo(Client1);
			_PrintClientInfo(Client2);
		}
		else
		{
			cout << endl << "The operation was canceled :(" << endl;
		}
	}
};

