#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBankClient.h"
#include<iomanip>
using namespace std;

class clsTotalBalancesScreen:protected clsScreen
{
     static void PrintClientRecordBalanceLine(clsBankClient Client)
     {
           cout << setw(37) << left <<""<< "| " << left << setw(15) << Client.AccountNumber();
           cout << "| " << left << setw(20) << Client.FullName();
           cout << "| " << left << setw(12) << Client.AccountBalance;
     }
public:

        static void  ShowTotalBalances()
        {
            
            vector<clsBankClient>vClient = clsBankClient::GetClientsList();
            string Title = "Total Balances";
            string SubTitle="Balances List(" +to_string( vClient.size())+ ") Client(s)";
            _DrawScreenHeader(Title,SubTitle);
            cout<<setw(37)<<left<<"" << "--------------------------------------------------------\n";
            cout << setw(37) << left << "| " << left << setw(15) << "Account Number";
            cout << "| " << left << setw(20) << "Full Name";
            cout << "| " << left << setw(12) << "Account Balance\n";
            cout << setw(37)<<"" << left << "--------------------------------------------------------\n";
            float TotalBalances = 0;
            for (clsBankClient& Client : vClient)
            {
                TotalBalances += Client.AccountBalance;
                PrintClientRecordBalanceLine(Client);
                cout << endl;
            }
            cout << setw(37)<<"" << left << "--------------------------------------------------------\n";

            cout << "\t\t\t\t\tTotal Balances = " << TotalBalances << endl;
            cout << "\t\t\t\t(" << clsUtility::NumberToText(TotalBalances) << ")" << endl;
        }
	
};

