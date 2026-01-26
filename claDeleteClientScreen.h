#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsInputValidate.h"
#include"clsUser.h"

using namespace std;

class claDeleteClientScreen:protected clsScreen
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

public:
	static void ShowDeleteClientScreen()
	{

		if (!ChechAccessRight(clsUser::pDeleteClient))
		{
			return;
		}

		_DrawScreenHeader("Delete Client Screen");
		cout << "Enter Account Number : ";
		string AccNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AccNumber))
		{
			cout << "Account Number Is NOT Exist, Enter Another one : ";
			cin >> AccNumber;
		}
		clsBankClient Client = clsBankClient::Find(AccNumber);
		_Print(Client);
		cout << endl << "Are You Sure You Want To Delete This Client ? ";
		char answer = 'Y';
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			if (Client.Delete())
			{
				cout << "\nClient Deleted Successfully :-)\n";

				_Print(Client);
			}
			else
			{
				cout << "\nError Client Was not Deleted\n";
			}
		}
	}
};

