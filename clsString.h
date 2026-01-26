#pragma once
class clsString
{
	string _Value;
public:
	clsString()
	{
		_Value = "";
	}
	clsString(string Value)
	{
		_Value = Value;
	}
	// Set & Get property
	void SetValue(string Value)
	{
		_Value = Value;
	}
	string GetValue()
	{
		return _Value;
	}

	_declspec(property(get = GetValue, put = SetValue))string Value;

	static short CountWords(string S1)
	{
		string Delim = " ";		// delimiter
		int pos = 0;
		int counter = 0;
		string sWord = "";

		// use find() function to get the position of the  delimiters
		while ((pos = S1.find(Delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos);
			if (!sWord.empty())
			{
				counter++;
			}
			S1.erase(0, pos + Delim.length());
		}
		if (!S1.empty())		// it counts the last word of the string.
		{
			counter++;
		}
		return counter;
	}

	short CountWords()
	{
		return CountWords(_Value);
	}

	static void PrintFirstLetterOfEachWord(string S1)
	{
		bool isFirstLetter = true;
		cout << "\nFirst letters of this string: \n";
		for (short i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && isFirstLetter)
			{
				cout << S1[i] << endl;
			}
			isFirstLetter = (S1[i] == ' ' ? true : false);
		}
	}
	void PrintFirstLetterOfEachWord()
	{
		PrintFirstLetterOfEachWord(_Value);
	}

	static string UpperAllString(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = toupper(S1[i]);
		}
		return S1;
	}
	string UpperAllString()
	{
		return UpperAllString(_Value);
	}

	static string LowerAllString(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = tolower(S1[i]);
		}
		return S1;
	}
	string LowerAllString()
	{
		return LowerAllString(_Value);
	}

	static char InvertCharacterCase(char char1)
	{
		return isupper(char1) ? tolower(char1) : toupper(char1);
	}

	string InvertAllStringLettersCase(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = InvertCharacterCase(S1[i]);
		}
		return S1;
	}
	string InvertAllStringLettersCase()
	{
		return InvertAllStringLettersCase(_Value);
	}

	bool IsVowel(char Ch1)
	{
		Ch1 = tolower(Ch1);
		return (Ch1 == 'o') || (Ch1 == 'e') || (Ch1 == 'u') || (Ch1 == 'i') || (Ch1 == 'a');
	}

	short CountVowelsInString(string S1)
	{
		int counter = 0;
		for (short i = 0; i < S1.length(); i++)
		{
			if (IsVowel(S1[i]))
			{
				counter++;
			}
		}
		return counter;
	}

	static void PrintEachWordInString(string S1)
	{
		string delim = " "; // delimiter  
		cout << "\nYour string wrords are: \n\n";
		short pos = 0;
		string sWord;	// define a string variable 

		// use find() function to get the position of the delimiters  
		while ((pos = S1.find(delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos);

			if (sWord != "")
			{
				cout << sWord << endl;
			}
			S1.erase(0, pos + delim.length());
			// erase() until positon and move to next word. 

		}
		if (S1 != "")
		{
			cout << S1 << endl; // it print last word of the string.
		}
	}

	void PrintEachWordInString()
	{
		return PrintEachWordInString(_Value);
	}

	//using vector 
	static vector<string> Split(string S1, string Delim)
	{

		vector<string> vString;

		short pos = 0;
		string sWord;  

		while ((pos = S1.find(Delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos); // store the word   
			// if (sWord != "")
			// {
			vString.push_back(sWord);
			//}

			S1.erase(0, pos + Delim.length()); 
		}

		if (S1 != "")
		{
			vString.push_back(S1); 
		}

		return vString;

	}

	vector<string> Split(string Delim)
	{
		return Split(_Value, Delim);
	}

	string ReverseWordsInString(string S1)
	{
		string S2 = "";
		vector<string>vString = Split(S1, " ");

		// declare iterator
		vector<string>::iterator iter = vString.end();
		while (iter != vString.begin())
		{
			--iter;
			S2 = *iter + " ";
		}

		S2 = S2.substr(0, S2.length() - 1); //remove last space.
		return S2;
	}

	static string RemovePunctuationsFromString(string S1)
	{
		string S2 = "";
		for (short i = 0; i < S1.length(); i++)
		{
			if (!ispunct(S1[i]))
			{
				S2 += S1[i];
			}
		}
		return S2;
	}

	string RemovePunctuationsFromString()
	{
		return RemovePunctuationsFromString(_Value);
	}

};

