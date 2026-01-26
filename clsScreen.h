#pragma once
#include <iostream>
#include"Global.h"
#include"clsDate.h"

using namespace std;

class clsScreen
{

protected:
	static void _DrawScreenHeader(string Title, string SubTitel = " ")
	{
		cout << "\t\t\t\t\t______________________________________";
		cout << "\n\n\t\t\t\t\t\t  " << Title;
		if (SubTitel != " ")
		{
			cout << "\n\t\t\t\t\t\t" << SubTitel;
		}
		cout << "\n\t\t\t\t\t______________________________________\n";

		cout << "\n\n\t\t\t\t\tUser: " << CurrentUser.UserName;
		cout << "\n\t\t\t\t\tDate: " << clsDate::DateToString(clsDate());
		cout << endl<<endl;
	}

	static bool ChechAccessRight(clsUser::enPermissions Permission)
	{
		if (!CurrentUser.CheckAccessPermissions(Permission))
		{
			cout << "\t\t\t\t----------------------------------------------------------";
			cout << "\n\n\t\t\t\t\tAccess Denied ! Contact your Admin";
			cout << "\n\t\t\t\t----------------------------------------------------------";
			return false;
		}
		else
			return true;
	}
};

