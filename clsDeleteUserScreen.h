#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsManageUsersScreen.h"
#include"clsInputValidate.h"

using namespace std;

class clsDeleteUserScreen : protected clsScreen
{

    static void _PrintUser(clsUser User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nUser Name   : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
        cout << "\n___________________\n";

    }

public:
	static void ShowDeleteUserScreen()
	{
		_DrawScreenHeader("Delete User Screen");
		cout << "Please Enter UserName: ";
		string UserName = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nUser is not found, choose another one: ";
			cin >> UserName;
		}
        clsUser User = clsUser::Find(UserName);
        _PrintUser(User);


        cout << "\nAre you sure you want to delete this User? y/n? ";
        char Answer = 'y';
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            if (User.Delete()) 
            {
                 cout << "\nUser deleted successfully :)\n";
                 _PrintUser(User);
            }

           else
           {
                cout << "\nThe operation was canceled.\n";
           }
        }
        
        
	}
};

