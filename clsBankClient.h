#pragma once
#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include "clsPerson.h"
#include"clsDate.h"


using namespace std;

class clsBankClient :public clsPerson
{

private:
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkForDelete = false;

	enum enMode
	{
		EmptyMode = 0,
		UpdateMode = 1,
		AddNewMode = 2,
		DeleteMode = 3
	};
	enMode _Mode;

public:
	
	struct stTransferLog
    {
        string DateTime;
        string AccNumberFrom;
        string AccNumberTo;
        float Amount;
        float BalanceFrom;
        float BalanceTo;
        string UserName;
    };

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

private:
	// class is the return type !!!  (I return the costructor)
	static clsBankClient _ConvertLineToClientObject(string Line, string Seperator = "#//#")
	{



		vector <string> vClient;
		vClient = clsString::Split(Line, Seperator);


		//////////////

		if (vClient.size() != 7)
		{
			// السطر غير صحيح، نعيد كائن فارغ
			return _GetEmptyClientObject();
		}

		///////////////

		return clsBankClient(enMode::UpdateMode, vClient[0], vClient[1], vClient[2], vClient[3], vClient[4]
			, vClient[5], stod(vClient[6]));
	}

	static stTransferLog _ConvertLineToTransferRecord(string Line, string Separator = "#//#")
	{
		vector <string> vDataLine = clsString::Split(Line, Separator);
		stTransferLog TransferLog;
		if (vDataLine.size() != 7)
		{
			return stTransferLog();
		}
		TransferLog.DateTime = vDataLine[0];
		TransferLog.AccNumberFrom = vDataLine[1];
		TransferLog.AccNumberTo = vDataLine[2];
		TransferLog.Amount = stof(vDataLine[3]);
		TransferLog.BalanceFrom = stof(vDataLine[4]);
		TransferLog.BalanceTo = stof(vDataLine[5]);
		TransferLog.UserName = vDataLine[6];

		return  TransferLog;
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static vector <clsBankClient> _LoadClientDataFromFile()
	{
		vector <clsBankClient> vClient;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);  //Read Mode
		if (MyFile.is_open())
		{
			string Line = " ";
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				vClient.push_back(Client);
			}
			MyFile.close();
		}
		return vClient;
	}

	static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
	{

		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.AccountNumber() + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += to_string(Client.AccountBalance);

		return stClientRecord;

	}

	static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
	{

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsBankClient C : vClients)
			{
				if (C._MarkForDelete == false)
				{
					DataLine = _ConverClientObjectToLine(C);
					MyFile << DataLine << endl;
				}


			}

			MyFile.close();

		}

	}

	void _Update()
	{
		vector <clsBankClient> _vClient;
		_vClient = _LoadClientDataFromFile();

		for (clsBankClient& C : _vClient)
		{
			if (C.AccountNumber() == AccountNumber())
			{
				C = *this;
				break;
			}
		}
		_SaveCleintsDataToFile(_vClient);
	}

	void _AddNew()
	{
		fstream	MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);
		if (MyFile.is_open())
		{
			string Line = _ConverClientObjectToLine(*this);
			MyFile << Line << endl;
			MyFile.close();
		}
	}


	static string _PrepareTransferLog(clsBankClient Client1, clsBankClient Client2, int Amount, string UserName,string Separator = "#//#")
	{
		string Line = "";
		Line = clsDate::GetSystemDateTimeString() + Separator;
		Line += Client1.AccountNumber() + Separator;
		Line += Client2.AccountNumber() + Separator;
		Line += to_string(Amount) + Separator;
		Line += to_string(Client1.AccountBalance) + Separator;
		Line += to_string(Client2.AccountBalance) + Separator;
		Line += UserName;
		return Line;
	}

public:


	//Property Get
	string AccountNumber()
	{
		return _AccountNumber;
	}

	//Property Set
	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}

	//Property Get
	string GetPinCode()
	{
		return _PinCode;
	}
	__declspec(property(get = GetPinCode, put = SetPinCode))string PinCode;

	//Property Set
	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}

	//Property Get
	float GetAccountBalance()
	{
		return _AccountBalance;
	}
	__declspec(property(get = GetAccountBalance, put = SetAccountBalance))float AccountBalance;

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	static clsBankClient Find(string AccountNumber)
	{
		fstream MyFile;
		vector<clsBankClient>vClient;
		MyFile.open("Clients.txt", ios::in);  //Read Mode
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.AccountNumber() == AccountNumber)
				{
					MyFile.close();
					return Client;
				}
				vClient.push_back(Client);
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccountNumber, string PinCode)
	{
		fstream MyFile;
		vector<clsBankClient>vClient;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
				{
					MyFile.close();
					return Client;
				}
				vClient.push_back(Client);
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount)
	{
		if (Amount > _AccountBalance)
		{
			return false;
		}
		else
		{
			_AccountBalance -= Amount;
			Save();
		}
		
	}

	enum enSaveResult {
		svFaildEmptyObject = 0, svSucceeded = 1, FaildAccountNumberExists = 2
	};

	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
			return enSaveResult::svFaildEmptyObject;
			break;

		case enMode::UpdateMode:

			_Update();
			return enSaveResult::svSucceeded;
			break;

		case enMode::AddNewMode:
			if (IsClientExist(_AccountNumber))
			{
				return enSaveResult::FaildAccountNumberExists;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResult::svSucceeded;
			}
			break;

		}
	}

	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}

	bool Delete()
	{
		vector <clsBankClient> vClients;
		vClients = _LoadClientDataFromFile();

		for (clsBankClient& C : vClients)
		{
			if (C.AccountNumber() == _AccountNumber)
			{
				C._MarkForDelete = true;
				break;
			}

		}

		_SaveCleintsDataToFile(vClients);

		*this = _GetEmptyClientObject();

		return true;

	}

	static vector <clsBankClient> GetClientsList()
	{
		return _LoadClientDataFromFile();
	}

	static void TransferLogRegester(clsBankClient Client1, clsBankClient Client2, int Amount, string UserName)
	{
		fstream MyFile;
		MyFile.open("TransferLogRegester.txt", ios::out | ios::app);
		if (MyFile.is_open())
		{
			string Line = _PrepareTransferLog(Client1, Client2, Amount, UserName);
			MyFile << Line << endl;
			MyFile.close();
		}
	}

	static vector<stTransferLog> GetTransferRegesterList()
	{
		fstream MyFile;
		vector <stTransferLog> vTransferRecord;
		MyFile.open("TransferLogRegester.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				stTransferLog TransferLog = _ConvertLineToTransferRecord(Line);
				vTransferRecord.push_back(TransferLog);
			}
			MyFile.close();
		}
		return vTransferRecord;
	}

};

