#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsUtil.h"

using namespace std;

class clsShowUserList : protected clsScreen
{

    static void _PrintUserRecordLine(clsUser User)
    {

        cout << "| " << setw(10) << left << User.AccountName();
        cout << "| " << setw(10) << left << User.Password();
        cout << "| " << setw(25) << left << User.FullName();
        cout << "| " << setw(25) << left << User.Email();
        cout << "| " << setw(12) << left << User.Phone();
        cout << "| " << setw(12) << left << User.Permission();
    }

public:
    static void ShowAllUserScreen()
    {

        vector<clsUser> vUsers = clsUser::GetUserInfo();

        string SubTitle = " (" + to_string(vUsers.size()) + ") Client(s).";
        _DrawScreenRecord("\tClient List Screen", SubTitle);
        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;
        cout << "| " << left << setw(10) << "Acc. Name";
        cout << "| " << left << setw(10) << "Password";
        cout << "| " << left << setw(25) << "User Name";
        cout << "| " << left << setw(25) << "User Email";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(12) << "Permissions";
        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;

        if (vUsers.size() == 0)

            cout << "\t\t\t\tNo Clients Available In the System!";

        else
            for (const clsUser &User : vUsers)
            {

                _PrintUserRecordLine(User);
                cout << endl;
            }

        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;
    }
};