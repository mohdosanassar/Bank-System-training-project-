#pragma once
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class clsString
{
private:

	string _Value = "";

public:

	clsString()
	{
		_Value = "";
	}

	clsString(string Value)
	{
		_Value = Value;
	}

	void SetValue(string Value)
	{
		_Value = Value;
	}
	string GetValue()
	{
		return _Value;
	}
	__declspec(property(get = GetValue, put = SetValue)) string Value;

	static size_t Length(string Line)
	{
		//short Counter = 0;

		//for (int i = 0; i < Value.length(); i++)
		//{
		//	Counter++;
		//}

		//return Counter;

		return (Line.length());
	}

	size_t Length()
	{
		return Length(_Value);
	}

	static vector<string>Split(string Line, string Seperator = " ")
	{
		vector < string> Result;
		size_t Pos = 0;
		string SubWord = "";
		string TempLine = Line;

		while ((Pos = TempLine.find(Seperator)) != string::npos)
		{
			SubWord = TempLine.substr(0, Pos);
			if (!SubWord.empty())
			{
				Result.push_back(SubWord);
			}

			TempLine.erase(0, Pos + Seperator.length());
		}

		if (!TempLine.empty())
		{
			Result.push_back(TempLine);
		}

		return Result;
	}

	vector<string>Split()
	{
		return Split(_Value);
	}

	static size_t CountWords(string Line, string Seperator = " ")
	{
		vector<string>SplittedLine = Split(Line, Seperator);
		return (SplittedLine.size());
	}

	size_t CountWords()
	{
		return (CountWords(_Value));
	}

	static string UpperFirstLetterOfEachWord(string Line)
	{
		string Result = "";
		bool IsFirstLetter = true;

		for (int i = 0; i < Line.length(); i++)
		{
			if (IsFirstLetter)
			{
				Result += toupper(Line[i]);
				IsFirstLetter = false;
			}
			else
			{
				Result += Line[i];
			}

			Line[i] == ' ' ? IsFirstLetter = true : IsFirstLetter = false;
		}

		return Result;
	}

	void UpperFirstLetterOfEachWord()
	{
		_Value = UpperFirstLetterOfEachWord(_Value);
	}

	static string LowerFirstLetterOfEachWord(string Line)
	{
		string Result = "";
		bool IsFirstLetter = true;

		for (int i = 0; i < Line.length(); i++)
		{
			if (IsFirstLetter)
			{
				Result += tolower(Line[i]);
				IsFirstLetter = false;
			}
			else
			{
				Result += Line[i];
			}

			Line[i] == ' ' ? IsFirstLetter = true : IsFirstLetter = false;
		}

		return Result;
	}

	void LowerFirstLetterOfEachWord()
	{
		_Value = LowerFirstLetterOfEachWord(_Value);
	}

	static string UpperAllString(string Line)
	{
		string Result = "";

		for (int i = 0; i < Line.length(); i++)
		{
			Result += toupper(Line[i]);
		}

		return Result;
	}

	void UpperAllString()
	{
		_Value = UpperAllString(_Value);
	}

	static string LowerAllString(string Line)
	{
		string Result = "";

		for (int i = 0; i < Line.length(); i++)
		{
			Result += tolower(Line[i]);
		}

		return Result;
	}

	void LowerAllString()
	{
		_Value = LowerAllString(_Value);
	}

	static char  InvertLetterCase(char char1)
	{
		return isupper(char1) ? tolower(char1) : toupper(char1);
	}

	static string InvertAllLettersCase(string Line)
	{
		string Result = "";

		for (int i = 0; i < Line.length(); i++)
		{
			Result += InvertLetterCase(Line[i]);
		}

		return Result;
	}

	void InvertAllLettersCase()
	{
		_Value = InvertAllLettersCase(_Value);
	}

	enum enWhatToCount { SmallLetters = 0, CapitalLetters = 1, All = 3 };

	static size_t CountLetters(string Line, enWhatToCount WhatToCount = enWhatToCount::All)
	{
		short Counter = 0;

		if (WhatToCount == enWhatToCount::All)
		{
			return Line.length();
		}

		for (int i = 0; i < Line.length(); i++)
		{
			if (WhatToCount == enWhatToCount::CapitalLetters && isupper(Line[i]))
			{
				Counter++;
			}

			if (WhatToCount == enWhatToCount::SmallLetters && islower(Line[i]))
			{
				Counter++;
			}
		}

		return Counter;
	}

	size_t CountLetters(enWhatToCount WhatToCount = enWhatToCount::All)
	{
		return CountLetters(_Value, WhatToCount);
	}

	static short CountCapitalLetters(string Line)
	{
		short Counter = 0;

		for (int i = 0; i < Line.length(); i++)
		{
			if (isupper(Line[i]))
			{
				Counter++;
			}
		}

		return Counter;
	}

	short CountCapitalLetters()
	{
		return CountCapitalLetters(_Value);
	}


	static short CountSmallLetters(string Line)
	{
		short Counter = 0;

		for (int i = 0; i < Line.length(); i++)
		{
			if (islower(Line[i]))
			{
				Counter++;
			}
		}

		return Counter;
	}

	short CountSmallLetters()
	{
		return CountSmallLetters(_Value);
	}

	static short CountSpecificLetter(string Line, char Letter, bool MatchCase = true)
	{
		short Counter = 0;

		if (!MatchCase)
		{
			Line = UpperAllString(Line);
			Letter = toupper(Letter);
		}

		for (int i = 0; i < Line.length(); i++)
		{
			if (Line[i] == Letter)
			{
				Counter++;
			}
		}

		return Counter;
	}

	short CountSpecificLetter(char Letter, bool MatchCase = true)
	{
		return CountSpecificLetter(_Value, Letter, MatchCase);
	}

	static bool IsVowel(char Letter)
	{
		return (toupper(Letter) == 'A' || toupper(Letter) == 'E' || toupper(Letter) == 'I' || toupper(Letter) == 'O' || toupper(Letter) == 'U');
	}

	static short CountVowels(string Line)
	{
		short Counter = 0;

		for (int i = 0; i < Line.length(); i++)
		{
			if (IsVowel(Line[i]))
			{
				Counter++;
			}
		}

		return Counter;
	}

	short CountVowels()
	{
		return CountVowels(_Value);
	}

	static string TrimLeft(string Line)
	{
		for (short i = 0; i < Line.length(); i++)
		{
			if (Line[i] != ' ')
			{
				return Line.substr(i, Line.length() - i);
			}
		}

		return "";
	}

	void TrimLeft()
	{
		_Value = TrimLeft(_Value);
	}

	static string TrimRight(string Line)
	{


		for (short i = 0; i < Line.length(); i++)
		{
			if (Line[i] == ' ')
			{
				return Line.substr(0, i - 1);
			}
		}

		return "";
	}

	void TrimRight()
	{
		_Value = TrimRight(_Value);
	}

	static string Trim(string Line)
	{
		return TrimLeft(TrimRight(Line));
	}

	void Trim()
	{
		_Value = Trim(_Value);
	}

	//static string JoinString(vector<string> vString, string Seperator = " ")
	//{
	//	string Result = "";

	//	for (int i = 0; i < vString.size() ; i++)
	//	{
	//		if (i < vString.size() - 1)
	//		{
	//			Result += vString[i];
	//		}
	//		else
	//		{
	//			Result += vString[i] + Seperator;
	//		}
	//	}

	//	return Result;
	//}

	static string JoinString(vector<string> vString, string Seperator = " ")
	{
		string Result = "";

		for (size_t i = 0; i < vString.size(); ++i)
		{
			if (i != 0)
			{
				Result += Seperator;
			}

			Result += vString[i];
		}

		return Result;
	}

	static string JoinString(string arrString[], string Seperator = " ")
	{
		string Result = "";
		short ArrayLength = (sizeof(string) / sizeof(arrString[0]));

		for (size_t i = 0; i < ArrayLength; i++)
		{
			if (i != 0)
			{
				Result += Seperator;
			}

			Result += arrString[i];
		}

		return Result;
	}

	static string ReverseWordsInString(string Line, string Seperator = " ")
	{
		string Result = "";
		vector<string> vString = Split(Line, Seperator);

		if (vString.empty())
		{
			return Result;  // Return empty string if input was empty
		}

		// Start from last element and go backwards
		for (size_t i = vString.size() - 1; ; i--)
		{
			Result += vString[i];

			if (i == 0) {
				break;  // Exit after processing first element
			}
			Result += Seperator;
		}

		return Result;
	}

	//static string ReverseWordsInString(string Line, string Seperator = " ")
	//{
	//	vector<string> vString = Split(Line, Seperator);
	//	string Result;

	//	for (auto it = vString.rbegin(); it != vString.rend(); ++it)
	//	{
	//		if (!Result.empty())
	//			Result += Seperator;
	//		Result += *it;
	//	}

	//	return Result;
	//}

	void ReverseWordsInString(string Seperator = " ")
	{
		_Value = ReverseWordsInString(_Value, Seperator);
	}

	static string ReplaceWord(string Line, string StringToReplace, string sRepalceTo, bool MatchCase = true)
	{
		string Result = "";
		vector<string> vString = Split(Line, " ");

		for (int i = 0; i < vString.size(); ++i)
		{
			if (MatchCase)
			{
				if (StringToReplace == vString[i])
				{
					vString[i] = sRepalceTo;
				}
			}
			else
			{
				if (UpperAllString(StringToReplace) == UpperAllString(vString[i]))
				{
					vString[i] = sRepalceTo;
				}
			}
		}

		// Join the words back into a single string
		Result = JoinString(vString, " ");
		return Result;
	}

	string ReplaceWord(string StringToReplace, string sRepalceTo, bool MatchCase = true)
	{
		return ReplaceWord(_Value, StringToReplace, sRepalceTo, MatchCase);
	}


	static string RemovePunctuations(string Line)
	{
		string Result = "";

		for (int i = 0; i < Line.length(); i++)
		{
			if (!ispunct(Line[i]))
			{
				Result += Line[i];
			}
		}

		return Result;
	}

	void RemovePunctuations()
	{
		_Value = RemovePunctuations(_Value);
	}
};