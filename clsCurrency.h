#pragma once
#include<iostream>
#include <string>
#include<vector>
#include<fstream>
#include"clsString.h"

using namespace std;

class clsCurrency
{
	enum enMode { EmptyMode = 0, UpdateMode = 1};
	enMode _Mode;
	string _Country;			// انا ما بدي اعدل غير على الريت ف الباقي رح يكونوا 
	string _CurrencyCode;		//Read Only Mode 
	string _CurrencyName;		// لانه ما بدي اسمح لحدا يعدل عليهم
	float _Rate;

	static clsCurrency _ConvertLineToDataObject(string Line, string Seperator = "#//#")
	{
		vector <string> vData;
		vData = clsString::Split(Line, Seperator);

		if (vData.size() != 4)
		{
			return clsCurrency(enMode::EmptyMode,"","","",0);
		}
		return clsCurrency(enMode::UpdateMode, vData[0], vData[1], vData[2], stof(vData[3]));
	}

	static vector <clsCurrency>_LoadCurrencyDataFromFile()
	{
		vector<clsCurrency> vCurrency;
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLineToDataObject(Line);
				vCurrency.push_back(Currency);
			}
			MyFile.close();
		}
		return vCurrency;
	}

	static string _ConverCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{

		string stCurrencyRecord = "";
		stCurrencyRecord += Currency.Country() + Seperator;
		stCurrencyRecord += Currency.CurrencyCode() + Seperator;
		stCurrencyRecord += Currency.CurrencyName() + Seperator;
		stCurrencyRecord += to_string(Currency.Rate());

		return stCurrencyRecord;

	}


	static void _SaveCurrencyDataToFile(vector <clsCurrency> vCurrencys)
	{

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsCurrency C : vCurrencys)
			{
				DataLine = _ConverCurrencyObjectToLine(C);
				MyFile << DataLine << endl;



			}

			MyFile.close();

		}

	}



	void _Update()
	{
		vector <clsCurrency> vCurrency = _LoadCurrencyDataFromFile();
		for (clsCurrency& C : vCurrency)
		{
			if (C.CurrencyCode() == CurrencyCode())
			{
				C = *this;
				break;
			}
		}
		_SaveCurrencyDataToFile(vCurrency);
	}

public:
	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	string Country()
	{
		return _Country;
	}

	string CurrencyCode()
	{
		return _CurrencyCode;
	}

	string CurrencyName()
	{
		return _CurrencyName;
	}

	void UpdateRate(float NewRate)
	{
		_Rate = NewRate;
		_Update();
	}

	float Rate()
	{
		return _Rate;
	}

	static clsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode = clsString::UpperAllString(CurrencyCode);
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLineToDataObject(Line);
				if (Currency.CurrencyCode() == CurrencyCode)
				{
					MyFile.close();
					return Currency;
				}
			}
		}
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);

	}

	static clsCurrency FindByCountry(string Country)
	{
		Country = clsString::UpperAllString(Country);
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLineToDataObject(Line);
				if (clsString::UpperAllString(Currency.Country()) == Country)
				{
					MyFile.close();
					return Currency;
				}
			}
		
		}
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);

	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency Currency =clsCurrency::FindByCode(CurrencyCode);
		return (!Currency.IsEmpty());
	}

	static vector <clsCurrency> GetCurrenciesList()
	{
		return _LoadCurrencyDataFromFile();
	}
};

