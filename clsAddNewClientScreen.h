#pragma once
#include <iostream>
#include"clsScreen.h"
#include"clsPerson.h"
#include"clsBankClient.h"
#include "clsInputValidate.h"
#include"clsUser.h"

using namespace std;
class clsAddNewClientScreen : protected clsScreen
{
	static void ReadClientInfo(clsBankClient &Client)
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
	static void _Print(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " <<Client.FirstName;
		cout << "\nLastName    : " <<Client.LastName;
		cout << "\nFull Name   : " <<Client.FullName();
		cout << "\nEmail       : " <<Client.Email;
		cout << "\nPhone       : " <<Client.Phone;
		cout << "\nAcc. Number : " <<Client.AccountNumber();
		cout << "\nPassword    : " <<Client.PinCode;
		cout << "\nBalance     : " <<Client.AccountBalance;
		cout << "\n___________________\n";

	}


public:
	static void ShowAddNewClientScreen()
	{

		if (!ChechAccessRight(clsUser::pAddNewClient))
		{
			return;
		}

	_DrawScreenHeader("Add New Client Screen");
	string AccNumber =clsInputValidate::ReadString();
	cout << "Please Enter Account Number : ";
	cin >> AccNumber;
	while (clsBankClient::IsClientExist(AccNumber))
	{
		cout << "Account Number Is Already Used, Enter Another One : ";
		cin >> AccNumber;
	}
	clsBankClient Client = clsBankClient::GetAddNewClientObject(AccNumber);
	ReadClientInfo(Client);
	clsBankClient::enSaveResult SaveResult;
    SaveResult = Client.Save();
    switch (SaveResult)
    {
    case clsBankClient::enSaveResult::svSucceeded:
        cout << "Account Added Successfully :)\n";
		_Print(Client);
        break;

    case clsBankClient::enSaveResult::svFaildEmptyObject:
        cout << "Error, Account was not save because its empty\n";
        break;

    case clsBankClient::FaildAccountNumberExists:
        cout << "Error, Account was not save because its already exist ! \n";
        break;

    }
	}
};

