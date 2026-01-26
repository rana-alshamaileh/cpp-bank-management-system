#pragma once
#include<iostream>
#include<iomanip>
#include<vector>
#include"clsBankClient.h"
#include"clsScreen.h"

using namespace std;

class clsTransferLogRegesterScreen : protected clsScreen
{
	static void _PrintTransferRegisterRecord(clsBankClient::stTransferLog Record)
	{
		cout << setw(8) << left << "" << "| " << left << setw(30) << Record.DateTime;
		cout << "| " << left << setw(10) << Record.AccNumberFrom;
		cout << "| " << left << setw(10) << Record.AccNumberTo;
		cout << "| " << left << setw(10) << Record.Amount;
		cout << "| " << left << setw(10) << Record.BalanceFrom;
		cout << "| " << left << setw(10) << Record.BalanceTo;
		cout << "| " << left << setw(20) << Record.UserName;
	}


public :
	static void ShowTransferLogRegesterScreen()
	{
		vector<clsBankClient::stTransferLog> vTransferLogs = clsBankClient::GetTransferRegesterList();
		string Titel = "Transfer Log List Screen";
		string SubTitel = "   (" + to_string(vTransferLogs.size()) + ") Record(s)";
		_DrawScreenHeader(Titel, SubTitel);

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________________\n" << endl;
			cout << setw(8) << left << "" << "| " << left << setw(30) << "Date/Time";
			cout << "| " << left << setw(10) << "s.Acct";
			cout << "| " << left << setw(10) << "d.Acct";
			cout << "| " << left << setw(10) << "Amount";
			cout << "| " << left << setw(10) << "s.Balance";
			cout << "| " << left << setw(10) << "d.Balance";
			cout << "| " << left << setw(20) << "User Name";
			cout << setw(8) << left << "" << "\n\t_______________________________________________________";
			cout << "_________________________________________________\n" << endl;

			if (vTransferLogs.size() == 0)
			{
				cout << "\t\t\t\tNo Logins Available In the System!";
			}
			else
			{
				for (clsBankClient::stTransferLog& T : vTransferLogs)
				{
					_PrintTransferRegisterRecord(T);
					cout << endl;
				}

			}
			cout << setw(8) << left << "" << "\n\t_______________________________________________________";
			cout << "_________________________________________________\n" << endl;
	}
};

