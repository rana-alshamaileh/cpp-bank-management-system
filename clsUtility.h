#pragma once

#include <iostream>
#include <cstdlib>
#include<ctime>

using namespace std;
class clsUtility
{
	enum enCharType;
	
	// Purpose: Generates a key string composed of four groups of 4 uppercase letters separated by hyphens.
	string GenerateKey()
	{
		string Key = "";  

		Key = GenerateWord(enCharType::CapitalLetter, 4) + "-";
		Key = Key + GenerateWord(enCharType::CapitalLetter, 4) + "-";
		Key = Key + GenerateWord(enCharType::CapitalLetter, 4) + "-";
		Key = Key + GenerateWord(enCharType::CapitalLetter, 4);

		return Key;
	}
public:

	static void  Srand()
	{
	// This ensures that we get a different sequence of random numbers on each run.
		srand((unsigned)time(NULL));
	}

	// Purpose: Generates a random integer between the specified range [From, To].
	static int RandomNumbers(int From, int To)
	{
		int Number = rand() % (To - From + 1) + From;
		return  Number;
	}

	// Purpose: Defines different character types for random character generation.
	enum enCharType
	{
		SamallLetter = 1,
		CapitalLetter = 2,
		Digit = 3,
		SpecialCharacter = 4,
		MixChars = 5
	};

	// Purpose: Returns a random character based on the specified character type.
	static char GetRandomCharacter(enCharType CharType)
	{
		if (CharType == MixChars)
		{
			CharType = (enCharType)RandomNumbers(1, 3);
		}

		switch (CharType)
		{
		case enCharType::SamallLetter:
			return (char)RandomNumbers(97, 122);
			break;

		case enCharType::CapitalLetter:
			return (char)RandomNumbers(65,90);
			break;

		case enCharType::Digit:
			return (char)RandomNumbers(48, 57);
			break;

		case enCharType::SpecialCharacter:
			return (char)RandomNumbers(33, 47);
			break;

		default:
			return (char)RandomNumbers(65, 90);
			break;
		}
	}

	// Purpose: Generates a random word of a specified length using characters from a given type.
		static string GenerateWord(enCharType CharType, short Length)
		{
			string Word;  
	
			for (int i = 1; i <= Length; i++)
			{
				Word = Word + GetRandomCharacter(CharType);
			}
			return Word;
		}

	// Purpose: Generates and prints a specified number of keys.
	void GenerateKeys(short NumberOfKeys)
	{
		for (int i = 1; i <= NumberOfKeys; i++)
		{
			cout << "Key [" << i << "] : ";
			cout << GenerateKey() << endl;
		}
	}

	static void FillArrayWithRandomNumbers(int arr[100], int& arrLength)
	{
		// random numbers between 1 and 100.
		for (int i = 0; i < arrLength; i++)
			arr[i] = RandomNumbers(1, 100);
	}

	static void FillArrayWithRandomWords(string arr[100], int arrLength, enCharType CharType, short Wordlength)
	{
		for (int i = 0; i < arrLength; i++)
			arr[i] = GenerateWord(CharType, Wordlength);

	}

	static void FillArrayFrom1ToN(int arr[100],int length )
	{
		for (int i = 0; i < length; i++)
		{
			arr[i] = i+1;
		}
	}

	static void PrintArray(int arr[100], int arrLength)
	{
		for (int i = 0; i < arrLength; i++)
			cout << arr[i] << " ";

		cout << "\n"; 
	}

	static void Swap(int& A, int& B)
	{
		int Temp;

		Temp = A;
		A = B;
		B = Temp;
	}

	static void Swap(double& A, double& B)
	{
		double Temp;

		Temp = A;
		A = B;
		B = Temp;
	}

	static void Swap(string& A, string& B)
	{
		string Temp;

		Temp = A;
		A = B;
		B = Temp;
	}

	static void Swap(char& A, char& B)
	{
		char Temp;

		Temp = A;
		A = B;
		B = Temp;
	}
	// for int
	static void ShuffleArray(int arr[100], int arrLength)
	{
		for (int i = 0; i < arrLength; i++)
		{
			Swap(arr[RandomNumbers(1, arrLength - 1)],arr[ RandomNumbers(1, arrLength)]);
		}
	}
	// for words
	static  void ShuffleArray(string arr[100], int arrLength)
	{

		for (int i = 0; i < arrLength; i++)
		{
			Swap(arr[RandomNumbers(1, arrLength) - 1], arr[RandomNumbers(1, arrLength) - 1]);
		}

	}

	static string EncryptText(string Text, short EncryptionKey = 2)
	{
		for (int i = 0; i <= Text.length(); i++)
		{
			Text[i] = char((int)Text[i] + EncryptionKey);
		}
		return Text;
	}

	static string DecryptText(string Text, short EncryptionKey = 2)
	{
		for (int i = 0; i <= Text.length(); i++)
		{
			Text[i] = char((int)Text[i] - EncryptionKey);
		}
		return Text;
	}

	static string  Tabs(short NumberOfTabs)
	{
		string t = "";

		for (int i = 1; i < NumberOfTabs; i++)
		{
			t = t + "\t";
			cout << t;
		}
		return t;

	}

	static string NumberToText(int Number)
	{
		if (Number == 0)
		{
			return "";
		}
		if (Number >= 1 && Number <= 19)
		{
			string	arr[] = { "","One","Tow","Three","Four","Five","Six","Seven","Eigth","Nine","Ten",
			"Eleven","Twilve","Therteen","Fourteen","Fifteen","Sixteen","Eigthteen","Nigthteen" };
			return arr[Number] + " ";
		}
		if (Number >= 20 && Number <= 99)
		{
			string arr[] = { "","","Townty","Therty","Fourty","Fifty","Sixty","Seventy","Eigthty","Ninty" };
			return arr[Number / 10] + " " + NumberToText(Number % 10);
		}
		if (Number >= 100 && Number <= 199)
		{
			return "One Handerd " + NumberToText(Number % 100);
		}
		if (Number >= 200 && Number <= 999)
		{
			return NumberToText(Number / 100) + "Handred " + NumberToText(Number % 100);
		}
		if (Number >= 1000 && Number <= 1999)
		{
			return "One Thousand " + NumberToText(Number % 1000);
		}
		if (Number >= 2000 && Number <= 999999)
		{
			return NumberToText(Number / 1000) + "Thoudand " + NumberToText(Number % 1000);
		}
		if (Number >= 1000000 && Number <= 1999999)
		{
			return "One Milion " + NumberToText(Number % 1000000);
		}
	}

	
};

