#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsMainScreen.h"
#include "Global.h"


using namespace std;

class clsLogIn : protected clsScreen
{

    static bool _Login()
    {
        bool LoginFailed = false;
        string UserName, Password;
        short Trials = 0;
        do
        {

            if (LoginFailed)
            {
                Trials++;
                cout << "\nInvalid USerName/Password !\n";
                cout << "You have " << (3 - Trials) << "Trials to Login\n\n";
            }
            if (Trials == 3)
            {
                cout << "You are Locked after 3 failed trails .\n";
                return false;
            }
            cout << "Enter Username : ";
            cin >> UserName;
            cout << "Enter Password : ";
            cin >> Password;
            CurrentUser = clsUser::Find(UserName, Password);

            LoginFailed = CurrentUser.IsEmpty();

        } while (LoginFailed);
        CurrentUser.LogIngegister();
        clsMainScreen::ShowMainMenuScreen();
        return true;
    }

public:
    static bool LogInScreen()
    {
        system("cls");
        _DrawScreenRecord("LogIn Screen");
        return _Login();
    }
};