#pragma once
#include<iostream>
#include<string>
#include "clsString.h"
#include <vector>
#include <fstream>
using namespace std;

class clsCurrency
{
private:

	enum enMode { EmptyMode = 0, UpdateMode = 1 };
	enMode _Mode;
	string _Country = "";
	string _CurrencyCode = "";
	string _CurrencyName = "";
	float _Rate = 0.0f;

	static clsCurrency _ConvertLineToCurrencyObject(string Line, string Seperator = "#//#")
	{
		vector<string> vInfo = clsString::Split(Line, Seperator);

		// Debug check
		if (vInfo.size() < 4)
		{
			cerr << "Error: Invalid line format - " << Line << endl;
			return _GetEmptyObject(); // Return empty object if parsing fails
		}

		try
		{
			float rate = stof(vInfo[3]); // Try converting
			return clsCurrency(enMode::UpdateMode, vInfo[0], vInfo[1], vInfo[2], rate);
		}
		catch (const invalid_argument& e)
		{
			cerr << "Invalid rate in line: " << Line << " (" << e.what() << ")" << endl;
			return _GetEmptyObject();
		}
		catch (const out_of_range& e)
		{
			cerr << "Rate out of range in line: " << Line << " (" << e.what() << ")" << endl;
			return _GetEmptyObject();
		}
	}

	static clsCurrency _GetEmptyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0.00);
	}

	static string _ConvertObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{
		string DataLine = "";

		DataLine += Currency.Country() + Seperator;
		DataLine += Currency.CurrencyCode() + Seperator;
		DataLine += Currency.CurrencyName() + Seperator;
		DataLine += to_string(Currency.Rate());

		return DataLine;
	}

	static void _SaveCurrencyDataToFile(vector<clsCurrency>vCurrencies)
	{
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::out); //overwrite

		if (MyFile.is_open())
		{
			for (clsCurrency Currency : vCurrencies)
			{
				MyFile << _ConvertObjectToLine(Currency) << endl;
			}

			MyFile.close();
		}
	}

	static vector<clsCurrency> _LoadCurrencysDataFromFile()
	{
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);
		vector<clsCurrency> vCurrencies;

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				if (!Line.empty())
				{
					clsCurrency currency = _ConvertLineToCurrencyObject(Line);
					if (!currency.IsEmpty()) // Only add valid currencies
					{
						vCurrencies.push_back(currency);
					}
				}
			}

			MyFile.close();
		}

		return vCurrencies;
	}

    void _Update()
	{
		vector<clsCurrency>vCurrencies = _LoadCurrencysDataFromFile();

		for (clsCurrency& Currency : vCurrencies)
		{
			if (Currency.CurrencyCode() == CurrencyCode())
			{
				Currency = *this;
				break;
			}
		}

		_SaveCurrencyDataToFile(vCurrencies);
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

	static vector <clsCurrency> GetAllUSDRates()
	{
		return _LoadCurrencysDataFromFile();
	}

	static vector <clsCurrency> GetCurrenciesList()
	{
		return _LoadCurrencysDataFromFile();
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

	static clsCurrency FindByCode(string Code)
	{
		vector<clsCurrency>vCurrencies = _LoadCurrencysDataFromFile();
		Code = clsString::UpperAllString(Code);

		for (clsCurrency& Currency : vCurrencies)
		{
			if (clsString::UpperAllString(Currency.CurrencyCode()) == Code)
			{
				return Currency;
			}
		}

		return _GetEmptyObject();
	}

	static clsCurrency FindByCountry(string Country)
	{
		vector<clsCurrency>vCurrencies = _LoadCurrencysDataFromFile();
		Country = clsString::UpperAllString(Country);

		for (clsCurrency& Currency : vCurrencies)
		{
			if (clsString::UpperAllString(Currency.Country()) == Country)
			{
				return Currency;
			}
		}

		return _GetEmptyObject();
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
		return (!Currency.IsEmpty());
	}

	float ConvertToUSD(float Amount)
	{
		return (float)(Amount / Rate());
	}

	float ConvertToOtherCurrency(float Amount, clsCurrency Currency2)
	{
		float AmountInUSD = ConvertToUSD(Amount);

		if (Currency2.CurrencyCode() == "USD")
		{
			return AmountInUSD;
		}

		return (float)(AmountInUSD * Currency2.Rate());
	}
};