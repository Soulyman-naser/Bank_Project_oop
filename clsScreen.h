#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsString.h"
#include <iomanip>
#include "Global.h"
#include "clsDate.h"

using namespace std;

class clsScreen
{
protected:
    static void _DrawScreenRecord(string Title, string SubTitle = "")
    {
        cout << setw(36) << left << " " << "_____________________________________________\n\n";
        cout << setw(37) << left << "\t\t " << Title << endl;
        if (SubTitle != "")
        {
            cout << setw(37) << left << "\n\t\t\t" << SubTitle << endl;
        }
        cout << setw(36) << left << " " << "_____________________________________________\n\n";

        cout << setw(36) << left << " " << "User : " << CurrentUser.AccountName() << endl;

        cout << setw(36) << left << " " << "Date : " << clsDate::DateToString(clsDate());
        cout << "\n\n";
    }

    static bool CheckAccessRight(clsUser::enPermission Permission)
    {
        if (!CurrentUser.CheckAccessPermissions(Permission))
        {
            cout << "\t\t\t\t\t_____________________________________________\n\n";
            cout << "\t\t\t\t\t  Access Denied! Contact your Admin \n\n";
            cout << "\t\t\t\t\t_____________________________________________\n\n";
            return false;
        }
        else
        {
            return true;
        }
    }
};