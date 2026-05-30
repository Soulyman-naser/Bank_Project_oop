#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsUser.h"
#include"clsUtil.h"

using namespace std;

class clsDeleteUserScreen : protected clsScreen
{
    static void _PrintUser(clsUser User)
    {
        cout << "\nInfo:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName();
        cout << "\nLastName    : " << User.LastName();
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email();
        cout << "\nPhone       : " << User.Phone();
        cout << "\nAcc. Number : " << User.AccountName();
        cout << "\nPassword    : " << User.Password();
        cout << "\nBalance     : " << User.Permission();
        cout << "\n___________________\n";
    }

public:
    static void ShowDeleteUserScreen()
    {
        _DrawScreenRecord("Delete User Screen");
        string AccountName = "";
        cout << "Please enter the Account Name for Client To Delete : ";
        AccountName = clsInputValidate::ReadString();
        while (!clsUser::IsUserExist(AccountName))
        {
            cout << "\nAccount Number is not found ,Choose another one : ";
            AccountName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(AccountName);
        _PrintUser(User);
        char Answer;
        cout << "Are You Sure you want Delete this Account ? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            if (User.DeleteUser())
            {
                cout << "\nAccount Delete Successfully :-)\n";
                _PrintUser(User);
            }
            else
            {
                cout << "\n ERROR , Account NOT delete :-(\n";
            }
        }
    }
};