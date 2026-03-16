#pragma once
#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"
using namespace std;

class clsCurrencyExchangeMainScreen : protected clsScreen
{
private:

    enum enCurrencyExchangeOption
    {
        eListCurrencies = 1, eFindCurrency = 2, eUpdateRate = 3, eCurrencyCalculator = 4, eMainMenue = 5
    };

    static short _ReadCurrencyExchangeOption()
    {
        cout << setw(40) << left << "" << "Choose what do you want to do? [1 to 5]? ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 5, "Enter Number between 1 to 5? ");
        return Choice;
    }

    static void _GoBackToCurrencyExchangeMenue()
    {
        cout << "\n\nPress any key to go back to Currency Exchange Menue...";
        system("pause>0");
        ShowCurrencyExchangeMenue();
    }

    static void _ShowAllCurrenciesListScreen()
    {
        system("cls");
        //cout << "Currencies list screen will be here\n";
        clsCurrenciesListScreen::ShowCurrencyListScreen();
        _GoBackToCurrencyExchangeMenue();
    }

    static void _ShowFindCurrenciesScreen()
    {
        system("cls");
        //cout << "Find Currencies screen will be here\n";
        clsFindCurrencyScreen::_ShowFindCurrencyScreen();
        _GoBackToCurrencyExchangeMenue();
    }

    static void _ShowUpdateRateScreen()
    {
        system("cls");
        //cout << "Update rate screen will be here\n";
        clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
        _GoBackToCurrencyExchangeMenue();
    }

    static void _ShowCurrencyCalculator()
    {
        system("cls");
        //cout << "Currency calculator screen will be here\n";
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
        _GoBackToCurrencyExchangeMenue();
    }


    static void _PerfromCurrencyExchangeMenueOption(enCurrencyExchangeOption CurrencyExchangeMenueOption)
    {
        switch (CurrencyExchangeMenueOption)
        {
        case enCurrencyExchangeOption::eListCurrencies:
            _ShowAllCurrenciesListScreen();
            break;
        case enCurrencyExchangeOption::eFindCurrency:
            _ShowFindCurrenciesScreen();
            break;
        case enCurrencyExchangeOption::eUpdateRate:
            _ShowUpdateRateScreen();
            break;
        case enCurrencyExchangeOption::eCurrencyCalculator:
            _ShowCurrencyCalculator();
            break;
        case enCurrencyExchangeOption::eMainMenue:
        {
            //do nothing here the main screen will handle it :-) ;
        }
        }
    }

public:

    static void ShowCurrencyExchangeMenue()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pCurrencyExchange))
        {
            return;// this will exit the function and it will not continue
        }

        system("cls");
        _DrawScreenHeader("\t Currency Exchange Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Currency Exchange Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerfromCurrencyExchangeMenueOption((enCurrencyExchangeOption)_ReadCurrencyExchangeOption());
    }
};