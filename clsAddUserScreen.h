#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsUser.h"

using namespace std;

class clsAddNewUser : protected clsScreen
{

    static int _ReadPermissionToSet()
    {
        int Permissions = 0;

        char Answer = 'n';
        cout << "Do you want to give full access?y/n?  ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
        {

            return -1;
        }
        else
        {
            cout << "Do you want to give access to:\n";
            cout << "\nShow Clint List:  ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
            {
                Permissions += clsUser::enPermission::ShowClient;
            }

            cout << "\nAdd New Client :  ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
            {
                Permissions += clsUser::enPermission::AddClient;
            }

            cout << "\nDelete Client :  ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
            {
                Permissions += clsUser::enPermission::DeleteClient;
            }

            cout << "\nUpdate Client Info :  ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
            {
                Permissions += clsUser::enPermission::UpdateClient;
            }

            cout << "\nFind Client :  ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
            {
                Permissions += clsUser::enPermission::FindClient;
            }

            cout << "\nTransaction :  ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
            {
                Permissions += clsUser::enPermission::TransactionClient;
            }

            cout << "\nManage User :  ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
            {
                Permissions += clsUser::enPermission::ManageUser;
            }
            cout << "\nLogin Register :  ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
            {
                Permissions += clsUser::enPermission::eLoginRegister;
            }
            return Permissions;
        }
    }
    static void _ReadUserInfo(clsUser &User)
    {

        cout << "Enter the First Name : ";
        User.SetFirstName(clsInputValidate::ReadString());
        cout << "Enter the Last Name : ";
        User.SetLastName(clsInputValidate::ReadString());
        cout << "Enter the Email : ";
        User.SetEmail(clsInputValidate::ReadString());
        cout << "Enter the Phone : ";
        User.SetPhone(clsInputValidate::ReadString());
        cout << "Enter the NewPassword : ";
        User.SetPassword(clsInputValidate::ReadString());
        cout << "Enter the Permissions: \n";
        User.SetPermissions(_ReadPermissionToSet());
    }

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
    static void AddUser()
    {
        _DrawScreenRecord("ADD User Screen");
        string AccountName = "";
        cout << setw(37) << " " << "Please enter the User Name for User To Add : ";
        AccountName = clsInputValidate::ReadString();
        while (clsUser::IsUserExist(AccountName))
        {
            cout << setw(37) << " " << "\nAccount Name is already using ,Choose another one : ";
            AccountName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::GetAddNewUser(AccountName);

        cout << setw(37) << " " << " Add User INFO : \n";
        cout << setw(37) << " " << "  --------------------- \n";
        _ReadUserInfo(User);

        _PrintUser(User);

        clsUser::enSaveResult SaveResult;
        SaveResult = User.Save();

        switch (SaveResult)
        {
        case clsUser::enSaveResult::SvFailedEmptyObject:
        {
            cout << setw(37) << " " << "\nError was not saved because it's Empty ";
            break;
        }
        case clsUser::enSaveResult::SvSucceeded:
        {
            cout << setw(37) << " " << "\n Account Add Successfully :-)";
            _PrintUser(User);
            break;
        }
        case clsUser::enSaveResult::SvFailedBecIsExist:
        {
            cout << setw(37) << " " << "\nError was not saved because it's already exist\n";
            break;
        }
        }
    }
};