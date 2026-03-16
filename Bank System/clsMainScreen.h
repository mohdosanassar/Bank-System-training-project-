#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include"clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyExchangeMainScreen.h"
#include "Global.h"
using namespace std;

class clsMainScreen :protected clsScreen
{
private:
    enum enMainMenueOptions
    {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
        eManageUsers = 7, eLoginRegister = 8, CurrencyExchangeMainScreen = 9,eExit = 10
    };

    static short _ReadMainMenueOption()
    {
        cout << setw(40) << left << "" << "Choose what do you want to do? [1 to 10]? ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 10, "Enter Number between 1 to 10? ");
        return Choice;
    }

    static  void _GoBackToMainMenue()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";
        system("pause>0");
        ShowMainMenue();
    }

    static void _ShowAllClientsScreen()
    {
        system("cls");
        //cout << "\nClient List Screen Will be here...\n";
        clsClientListScreen::ShowClientsList();
        _GoBackToMainMenue();
    }

    static void _ShowAddNewClientScreen()
    {
        system("cls");
        //cout << "\nAdd new client Screen Will be here...\n";
        clsAddNewClientScreen::ShowAddNewClientScreen();
        _GoBackToMainMenue();
    }

    static void _ShowDeleteClientScreen()
    {
        system("cls");
        //cout << "\nDelete client Screen Will be here...\n";
        clsDeleteClientScreen::ShowDeleteClientScreen();
        _GoBackToMainMenue();
    }

    static void _ShowUpdateClientInfoScreen()
    {
        system("cls");
        //cout << "\nUpdate client info Screen Will be here...\n";
        clsUpdateClientScreen::ShowUpdateClientScreen();
        _GoBackToMainMenue();
    }

    static void _ShowFindClientScreen()
    {
        system("cls");
        //cout << "\nFind client Screen Will be here...\n";
        clsFindClientScreen::ShowFindClientScreen();
        _GoBackToMainMenue();
    }

    static void _ShowTransactionsScreen()
    {
        system("cls");
        //cout << "\nTransactions Screen Will be here...\n";
        clsTransactionsScreen::ShowTransactionsMenue();
        _GoBackToMainMenue();
    }

    static void _ShowManageUsersScreen()
    {
        system("cls");
        //cout << "\Manage users Screen Will be here...\n";
        clsManageUsersScreen::ShowManageUsersMenue();
        _GoBackToMainMenue();
    }

    static void _ShowLoginRegisterScreen()
    {
        system("cls");
        //cout << "\Manage users Screen Will be here...\n";
        clsLoginRegisterScreen::ShowLoginRegisterScreen();
        _GoBackToMainMenue();
    }

    static void _ShowCurrencyExchangeMainScreen()
    {
        system("cls");
        //cout << "\Manage users Screen Will be here...\n";
        clsCurrencyExchangeMainScreen::ShowCurrencyExchangeMenue();
        _GoBackToMainMenue();
    }

    /*static void _ShowEndScreen()
    {
        system("cls");
        cout << "\nEnd Screen Will be here...\n";
    }*/

    static void _Logout()
    {
        CurrentUser = clsUser::Find("", "");
        // You can't call LoginScreen here because the compiler will get confused
        // MainScreen Got called in the first place using LoginScreen
        // so login screen need to finish it compiling 
        // but if you call it here you will get compiling error
    }

    static void _PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
    {
        switch (MainMenueOption)
        {
        case clsMainScreen::eListClients:
            _ShowAllClientsScreen();
            break;
        case clsMainScreen::eAddNewClient:
            _ShowAddNewClientScreen();
            break;
        case clsMainScreen::eDeleteClient:
            _ShowDeleteClientScreen();
            break;
        case clsMainScreen::eUpdateClient:
            _ShowUpdateClientInfoScreen();
            break;
        case clsMainScreen::eFindClient:
            _ShowFindClientScreen();
            break;
        case clsMainScreen::eShowTransactionsMenue:
            _ShowTransactionsScreen();
            break;
        case clsMainScreen::eManageUsers:
            _ShowManageUsersScreen();
            break;
        case clsMainScreen::eLoginRegister:
            _ShowLoginRegisterScreen();
            break;
        case clsMainScreen::CurrencyExchangeMainScreen:
            _ShowCurrencyExchangeMainScreen();
            break;
        case clsMainScreen::eExit:
            _Logout();
            break;
        }
    }

public:
     
    static void ShowMainMenue()
    {
        system("cls");
        clsScreen::_DrawScreenHeader("MainMenuScreen");
        cout << "\t\t\t\t\t=========================================\t\t\t\t\t\n";
        cout << "\t\t\t\t\tMain Menu\t\t\t\t\t\n";
        cout << "\t\t\t\t\t=========================================\t\t\t\t\t\n";
        cout << "\t\t\t\t\t[1] Show clients screen\t\t\t\t\t\n";
        cout << "\t\t\t\t\t[2] Add new client\t\t\t\t\t\n";
        cout << "\t\t\t\t\t[3] Delete client\t\t\t\t\t\n";
        cout << "\t\t\t\t\t[4] Update client info\t\t\t\t\t\n";
        cout << "\t\t\t\t\t[5] Find client\t\t\t\t\t\n";
        cout << "\t\t\t\t\t[6] Transactions\t\t\t\t\t\n";
        cout << "\t\t\t\t\t[7] Manage users\t\t\t\t\t\n";
        cout << "\t\t\t\t\t[8] Login Register\t\t\t\t\t\n";
        cout << "\t\t\t\t\t[9] Currency Exchange Screen\t\t\t\t\t\n";
        cout << "\t\t\t\t\t[10] LogOut\t\t\t\t\t\n";
        cout << "\t\t\t\t\t=========================================\t\t\t\t\t\n";
        _PerfromMainMenueOption((enMainMenueOptions)_ReadMainMenueOption());
    }
};