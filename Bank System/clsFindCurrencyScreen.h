#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"
#include <iomanip>

class clsFindCurrencyScreen : protected clsScreen
{
private:
	static void _PrintCurrencyLineRecord(clsCurrency Currency)
	{
		cout << "___________________________________________\n";
		cout << "Country          : " << Currency.Country() << endl;
		cout << "CurrencyCode     : " << Currency.CurrencyCode() << endl;
		cout << "CurrencyName     : " << Currency.CurrencyName() << endl;
		cout << "Currency Rate(1$): " << Currency.Rate() << endl;
		cout << "___________________________________________\n";
	}

	static void _ShowResults(clsCurrency Currency)
	{
		if (!Currency.IsEmpty())
		{
			cout << "\nCurrency Found :-)\n";
			_PrintCurrencyLineRecord(Currency);
		}
		else
		{
			cout << "\nCurrency Was not Found :-(\n";
		}
	}

public:

	static void _ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("\t  Find Currency Screen");

		short Choice = 0;
		cout << "Find By [1] Code [2] Country?";
		cin >> Choice;

		while (Choice != 1 && Choice != 2)
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid Input, please enter 1 OR 2:\n";
			cin >> Choice;
		}

		if (Choice == 1)
		{
			string Code = "";
			cout << "Please enter Currency code: ";
			Code = clsInputValidate::ReadString();
			clsCurrency Currency1 = clsCurrency::FindByCode(Code);
			_ShowResults(Currency1);
		}
		if (Choice == 2)
		{
			string Country = "";
			cout << "Please enter Country name: ";
			Country = clsInputValidate::ReadString();
			clsCurrency Currency2 = clsCurrency::FindByCountry(Country);
			_ShowResults(Currency2);
		}
	}
};