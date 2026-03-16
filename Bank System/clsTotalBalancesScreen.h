#pragma once
#include <iostream>
#include"clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsTotalBalancesScreen : protected clsScreen
{
private:

    static void _PrintClientBalanceLine(clsBankClient Client)
    {
        cout << "| " << setw(15) << left << Client.AccountNumber();
        cout << "| " << setw(20) << left << Client.GetFullName();
        cout << "| " << setw(12) << left << Client.AccountBalance;
    }

public:

    static void ShowTotalBalancesScreen()
    {
        vector<clsBankClient>vClients = clsBankClient::GetClientsList();
        string Title = "\t  Balances List Screen";
        string SubTitle = "\t    (" + to_string(vClients.size()) + ") Client(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << "\n\t\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
        cout << "\n\t\t\t\t_______________________________________________________\n";
        //cout << "_________________________________________\n" << endl;
        cout << "\t\t\t\t";
        cout << "| " << left << setw(15) << "Accout Number";
        cout << "| " << left << setw(20) << "Name";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n\t\t\t\t_______________________________________________________\n";
        //cout << "_________________________________________\n" << endl;
        if (vClients.size() == 0)
        {
            cout << "\t\t\t\tNo Clients Available In the System!";
        }
        else
        {
            for (clsBankClient Client : vClients)
            {
                cout << "\t\t\t\t";
                _PrintClientBalanceLine(Client);
                cout << endl;
            }
        }
        cout << "\n\t\t\t\t_______________________________________________________\n";
        //cout << "_________________________________________\n" << endl;

        double TotalBalances = clsBankClient::GetTotalBalances();
        cout << "\t\t\t\tTotal Balances = " << TotalBalances << endl;
        cout << "\t\t\t\t(" << clsUtil::NumberToText(TotalBalances) << ")\n";
    }
};