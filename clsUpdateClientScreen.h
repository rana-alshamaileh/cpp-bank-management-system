#pragma once
#include<iostream>
#include"clsScreen.h"
#include "clsInputValidate.h"
#include"clsBankClient.h"
using namespace std;
class clsUpdateClientScreen:protected clsScreen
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

	static void _ReadClientInfo(clsBankClient& Client)
	{
		cout << "\nEnter First Name: ";
		Client.FirstName = clsInputValidate::ReadString();

		cout << "\nEnter LastName: ";
		Client.LastName = clsInputValidate::ReadString();

		cout << "\nEnter Email: ";
		Client.Email = clsInputValidate::ReadString();

		cout << "\nEnter Phone: ";
		Client.Phone = clsInputValidate::ReadString();

		cout << "\nEnter PinCode: ";
		Client.PinCode = clsInputValidate::ReadString();

		cout << "\nEnter Account Balance: ";
		Client.AccountBalance = clsInputValidate::ReadFloatNumber();
	}


public:
	static void ShowUpdateClientScreen()
	{

		if (!ChechAccessRight(clsUser::pUpdateClients))
		{
			return;
		}

		_DrawScreenHeader("Update Client Screen");
		cout << "Enter Client Account Number : ";
		string AccNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AccNumber))
		{
			cout << "Account Number Is NOT Exist, Enter Another one : ";
			cin >> AccNumber;
		}
		clsBankClient Client = clsBankClient::Find(AccNumber);
		_Print(Client);

		_ReadClientInfo(Client);
		clsBankClient::enSaveResult SaveResult;
		SaveResult = Client.Save();
		switch (SaveResult)
		{
		case  clsBankClient::enSaveResult::svSucceeded:

			cout << "\nAccount Updated Successfully :-)\n";
			_Print(Client);
			break;

		case clsBankClient::enSaveResult::svFaildEmptyObject:

			cout << "\nError account was not saved because it's Empty";
			break;
		}
	}
};

