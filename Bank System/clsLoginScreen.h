#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsMainScreen.h"
#include "Global.h"
using namespace std;

class clsLoginScreen : protected clsScreen
{
private:
	static bool _Login()
	{
		bool LoginFaild = false;
		string UserName = "", PassWord = "";
		short FaildLoginCount = 0;

		do {
			if (LoginFaild)
			{
				FaildLoginCount++;
				cout << "\nInvlaid Username/Password!";
				cout << "\nYou have " << (3 - FaildLoginCount)
					<< " Trial(s) to login.\n\n";
			}
			if (FaildLoginCount == 3)
			{
				cout << "You are locked after 3 failed trails\n";
				return false;
			}

			cout << "\nEnter UserName: \n";
			cin >> UserName;

			cout << "\nEnter PassWord\n";
			cin >> PassWord;

			CurrentUser = clsUser::Find(UserName, PassWord);
			LoginFaild = CurrentUser.IsEmpty();

		} while (LoginFaild);

		CurrentUser.RegisterLogIn();
		clsMainScreen::ShowMainMenue();
		return true;
	}

public:
	static bool ShowLoginScreen() 
	{
		system("cls");
		_DrawScreenHeader("\t  Login Screen");
		return _Login();
	}
};