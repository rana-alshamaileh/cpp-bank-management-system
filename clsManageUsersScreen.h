#pragma once
#include<iostream>
#include<iomanip>
#include"clsInputValidate.h"
#include"clsScreen.h"
#include"clsListUsersScreen.h"
#include"clsAddNewUserScreen.h"
#include"clsDeleteUserScreen.h"
#include"clsUpdateUserScreen.h"
#include"clsFindUserScreen.h"

using namespace std;

class clsManageUsersScreen : protected clsScreen
{

	enum enManageUsersMenueOption
	{
		eList=1, eAdd=2, eDelete=3,
		eUpdate=4, eFind=5, eMainMenue=6
	};

	short static _ReadManageUsresMenueOption()
	{
		cout<<setw(37)<<left<<"" << "Choose what do you want to do ? [1 to 6] ? ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "Enter number between [1 to 6] : ");
		return Choice;
	}

	void static _GoBackToMainMenue()
	{
		cout << setw(37) << left << "" << "Press any key to go back ...\n";
		system("pause>0");
		ShowManageUsersMenue();
	}

	void static _ShowListUsresScreen()
	{
		//cout << "List User Menue Will Be Here\n";
		clsListUsersScreen::ShowUsersList();
	}

	void static _ShowAddUserScreen()
	{
		//cout << "Add User Screen Will Be Here\n";
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}

	void static _ShowDeleteUserScreen()
	{
		//cout << "Delete User Screen Will Be Here\n";
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}

	void static _ShowUpdateUserScreen()
	{
		//cout << "Update User Screen Will Be Here\n";

		clsUpdateUserScreen::ShowUpdateUserScreen();
	}

	void static _ShowFindUserScreen()
	{
		//cout << "Find User Screen Will Be Here\n";
	
		clsFindUserScreen::ShowFindUserScreen();
	}

	void static _PerformManageUsersOption(enManageUsersMenueOption Option)
	{
		switch (Option)
		{
		case enManageUsersMenueOption::eList:
			system("cls");
			_ShowListUsresScreen();
			_GoBackToMainMenue();
			break;

		case enManageUsersMenueOption::eAdd:
			system("cls");
			_ShowAddUserScreen();
			_GoBackToMainMenue();
			break;

		case enManageUsersMenueOption::eDelete:
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToMainMenue();
			break;

		case enManageUsersMenueOption::eUpdate:
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToMainMenue();
			break;

		case enManageUsersMenueOption::eFind:
			system("cls");
			_ShowFindUserScreen();
			_GoBackToMainMenue();
			break;

		case enManageUsersMenueOption::eMainMenue:

		{}
		}
	
	}

public:
	void static ShowManageUsersMenue()
	{

		if (!ChechAccessRight(clsUser::pManageUsers))
		{
			return;
		}

		system("cls");
		_DrawScreenHeader("Manage Users Screen");
		cout << "\n";
		cout << setw(37) << left << "" << "==========================================\n";
		cout << setw(37) << left << "" << "\t\tManage User Menue\n";
		cout << setw(37) << left << "" << "==========================================\n";
		cout << setw(37) << left << "" << "[1] List Users\n";
		cout << setw(37) << left << "" << "[2] Add New User\n";
		cout << setw(37) << left << "" << "[3] Delete User\n";
		cout << setw(37) << left << "" << "[4] Update User\n";
		cout << setw(37) << left << "" << "[5] Find User\n";
		cout << setw(37) << left << "" << "[6] Main Menue\n";
		cout << setw(37) << left << "" << "==========================================\n";
		_PerformManageUsersOption((enManageUsersMenueOption)_ReadManageUsresMenueOption());
	}
};

