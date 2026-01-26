#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsInputValidate.h"

using namespace std;

class clsWithdrawScreen:protected clsScreen
{
	static void _Print(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << Client.FirstName;
		cout << "\nLastName    : " << Client.LastName;
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nEmail       : " << Client.Email;
		cout << "\nPhone       : " << Client.Phone;
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nPassword    : " << Client.PinCode;
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";

	}

	static string _ReadAccountNumber()
	{
		cout << "Please enter account number ? ";
		string AccNumber = clsInputValidate::ReadString();
		return AccNumber;
	}
public:
	void static ShowWithdrawScreen()
	{
		_DrawScreenHeader("Withdraw Screen");
		string AccountNumber = _ReadAccountNumber();
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "Client with [" << AccountNumber << "] dose not exist.\n";
			cin >> AccountNumber;
		}
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_Print(Client);
		char answer = 'n';
		cout << "\nPlease enter deposit amount ? ";
		float Amount = clsInputValidate::ReadFloatNumber();
		cout << "Are you sure you want to perform this transaction ? ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			if (Client.Withdraw(Amount))
			{
				cout << "\nAmount Withdraw Successfully.\n";
				cout << "\nNew Balance Is : " << Client.AccountBalance;
			}
			else
			{
				cout << "\nCannot withdraw, Insuffecient Balance\n";
				cout << "\nAmount to draw is : " << Amount;
				cout << "\nYour Balanec : " << Client.AccountBalance;
			}
		}
		
	}
};

