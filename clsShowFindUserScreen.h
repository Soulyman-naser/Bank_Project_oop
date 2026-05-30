#pragma once
#include <iostream>
#include "clsShowUserManagment.h"
#include "clsUser.h"
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include"clsUtil.h"

using namespace std;

class clsShowFindUserScreen : protected clsScreen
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
    static void FindUser()
    {
        _DrawScreenRecord("Find User Screen");
        string AccountName;
        cout << "Please enter the Account Name for Client To Find : ";
        AccountName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(AccountName))
        {
            cout << "\nAccount Name is not found ,Choose another one : ";
            AccountName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(AccountName);

        if (User.IsEmpty())
        {
            cout << "I Can not Found User \n";
            
        }
        else
        {
            cout << "\n Find User INFO : \n";
            cout << "  --------------------- \n";
            _PrintUser(User);
        }
    }
};