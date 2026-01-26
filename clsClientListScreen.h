#pragma once

#include<iostream>
#include<iomanip>
#include<vector>
#include"clsScreen.h"
#include"clsBankClient.h"
using namespace std;
class clsClientListScreen:protected clsScreen
{
    static void _PrintClientRecordLine(clsBankClient Client)
    {
        cout<<setw(8) << left << "" <<"| " << setw(15) << left << Client.AccountNumber();
        cout << left << "" <<"| " << setw(20) << left << Client.FullName();
        cout << left << "" <<"| " << setw(12) << left << Client.Phone;
        cout << left << "" <<"| " << setw(20) << left << Client.Email;
        cout << left << "" <<"| " << setw(10) << left << Client.PinCode;
        cout << left << "" <<"| " << setw(12) << left << Client.AccountBalance;
    }

public:
    static void ShowClientListScreen()
    {

        if (!ChechAccessRight(clsUser::pListClients))
        {
            return;
        }
        system("cls");

        vector<clsBankClient>vClient = clsBankClient::GetClientsList();
        string Title = "Client Screen List";
        string SubTitle = "   (" + to_string(vClient.size()) + ") Client(s)";
        _DrawScreenHeader(Title,SubTitle);
        cout<<setw(8) << left << "" << "\n\t ------------------------------------------------";
        cout<<"-----------------------------------------------\n";
        cout<<setw(8)<<left<<"" << "| " << setw(15) << left << "Account Number";
        cout<<"| " << setw(20) << left << "Client Name";
        cout<<"| " << setw(12) << left << "Phone";
        cout<<"| " << setw(20) << left << "Email";
        cout<<"| " << setw(10) << left <<"Pin Code";
        cout<<"| " << setw(12) << left << "Balance";
        cout << setw(8) << left << "" << "\n\t ------------------------------------------------";
        cout << "-----------------------------------------------\n";

        for (clsBankClient& Client : vClient)
        {
            _PrintClientRecordLine(Client);
            cout << endl;
        }
    }
};

