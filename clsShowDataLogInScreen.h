#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "clsDate.h"

using namespace std;

class clsLogInScreen : protected clsScreen
{
    static void _PrintDataLoginRecordLine(clsUser::stLoginRegister stData)
    {

        cout << "| " << setw(30) << left << stData._Date;
        cout << "| " << setw(20) << left << stData._UserName;
        cout << "| " << setw(20) << left << clsUtil::DecryptText(stData._Passwords,5);
        cout << "| " << setw(20) << left << stData._Permissions;
    }

public:
    static void ShowAllUSerLoginScreen()
    {
        if(!CheckAccessRight(clsUser::enPermission::eLoginRegister))
        {
            return;
        }
        

        vector<clsUser::stLoginRegister> vUserLogin = clsUser::GetLoginRegisterList();

        string SubTitle = " (" + to_string(vUserLogin.size()) + ") Record(s).";
        _DrawScreenRecord("Login Register ListScreen", SubTitle);
        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;
        cout << "| " << left << setw(30) << "Data/Time";
        cout << "| " << left << setw(20) << "User Name";
        cout << "| " << left << setw(20) << "Password";
        cout << "| " << left << setw(20) << "Permissions";
        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;

        if (vUserLogin.size() == 0)

            cout << "\t\t\t\tNo User Available In the System!";

        else
            for (const clsUser::stLoginRegister &UserLog : vUserLogin)
            {

                _PrintDataLoginRecordLine(UserLog);
                cout << endl;
            }

        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;
    }
};