#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsMainScreen.h"
#include"Global.h"

using namespace std;

class clsLoginScreen : protected clsScreen
{

	static bool _Login()
	{
		bool LoginFaild = false;
		string UserName, Password;
		short counter = 0;
		do
		{
			if (LoginFaild ) 
			{
				counter++;
				cout << "\nInvalied UserName/Password\n";
				
				cout << "You have " << (3-counter) << " Trial(s) left.\n\n";
				
			}

			if (counter == 3)
			{
					cout << "\nYou are locked after 3 faild\n\n";
					return false;
			}

			cout << "\nEnter UserName: ";
			cin >> UserName;
			cout << "Enter Password: ";
			cin >> Password;

			CurrentUser = clsUser::Find(UserName, Password);
			LoginFaild = CurrentUser.IsEmpty();

			
		} while (LoginFaild);

		CurrentUser.RegesterLogin();
		clsMainScreen::ShowMainMenue();
		return true;
	}

public:

	

	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("  Login Screen");
		return _Login();
	}
};

