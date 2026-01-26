#pragma once
#include <iostream>
#include<fstream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsBankClient.h"

using namespace std;

class clsFindClientScreen:protected clsScreen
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
	void static ShowFindClientScreen()
	{

		if (!ChechAccessRight(clsUser::pFindClient))
		{
			return;
		}

		_DrawScreenHeader("Find Client Screen");
		cout << "Please Enter Account Number : ";
		string AccNumber=clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AccNumber))
		{
			cout << "Account Number Is NOT Exist, Enter Another one : ";
			cin >> AccNumber;
		}
		clsBankClient Client = clsBankClient::Find(AccNumber);
		if (!Client.IsEmpty())
		{
			cout << "Client Found :)\n";
		}
		else
		{
			cout << "Client was NOT found \n";
		}
		_Print(Client);
	}
};

