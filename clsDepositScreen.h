#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsBankClient.h"

using namespace std;

class clsDepositScreen : protected clsScreen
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
	static void ShowDepsitScreen()
	{
		_DrawScreenHeader("Transaction Screen");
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
		float Banlance = clsInputValidate::ReadFloatNumber();
		cout << "Are you sure you want to perform this transaction ? ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			Client.Deposit(Banlance);
			cout << "New Balance Is : " << Client.AccountBalance<< endl;
		}
		else
		{
			cout << "Operation was cancelled\n";
		}

	}

};

