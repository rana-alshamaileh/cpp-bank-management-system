#pragma once
#include<iostream>
#include"clsCurrency.h"
#include"clsScreen.h"
#include"clsString.h"
#include"clsInputValidate.h"

using namespace std;

class clsCurrencyCalculatorScreen : protected clsScreen
{

	static void _PrintCurrencyInfo(clsCurrency Currency)
	{
		cout << "_________________________________" << endl;
		cout << "Country  :  " << Currency.Country() << endl;
		cout << "Code     :  " << Currency.CurrencyCode() << endl;
		cout << "Name     :  " << Currency.CurrencyName() << endl;
		cout << "Rate(1$) :  " << Currency.Rate() << endl;
		cout << "_________________________________" << endl;
	}

	static float _ConvertToUSD(float Amount, clsCurrency CurrencyFrom)
	{
		return Amount / CurrencyFrom.Rate();
	}

public:
	static void ShowCurrencyCalculatorScreen()
	{
		
		char Answer = 'n';
		do
		{
			system("cls");
			_DrawScreenHeader(" Currency Calculator");
			cout<<endl << "Please Enter Currency Code 1: ";
			string CodeFrom = clsInputValidate::ReadString();
			clsCurrency CurrencyFrom = clsCurrency::FindByCode(CodeFrom);
			while (CurrencyFrom.IsEmpty())
			{
				cout << "Currency Code Not Found Enter Another One: ";
			    CodeFrom = clsInputValidate::ReadString();
				CurrencyFrom = clsCurrency::FindByCode(CodeFrom);
			}

			cout << endl << "Please Enter Currency Code 2: ";
			string CodeTo = clsInputValidate::ReadString();
			clsCurrency CurrencyTo = clsCurrency::FindByCode(CodeTo);
			while (CurrencyTo.IsEmpty())
			{
				cout << "Currency Code Not Found Enter Another One: ";
				CodeTo = clsInputValidate::ReadString();
				CurrencyTo = clsCurrency::FindByCode(CodeTo);
			}

			cout <<endl<< "Enter Amount to Exchange: ";
			float Amount = clsInputValidate::ReadFloatNumber();

			cout<<endl << "Convert From :"<<endl;
			_PrintCurrencyInfo(CurrencyFrom);

			float Result = _ConvertToUSD(Amount, CurrencyFrom);
			cout << Amount << " " << CurrencyFrom.CurrencyCode()<<" = "<<Result<<" " << CurrencyTo.CurrencyCode();
			
			if (CurrencyTo.CurrencyCode() != "USD")
			{
				cout << endl << endl<<"Converting from USD to: "<<endl;
				_PrintCurrencyInfo(CurrencyTo);
				cout<<endl << Amount << " " << CurrencyFrom.CurrencyCode() << " = " << Result * CurrencyTo.Rate()<<" " << CurrencyTo.CurrencyCode();
			}

			cout<<endl<<endl << "Do you want to perform another calculation? y/n? ";
			cin >> Answer;
		} while (Answer=='y'||Answer=='Y');
	}
};

