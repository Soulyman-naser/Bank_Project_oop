#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsMainScreen.h"
#include "clsInputValidate.h"
#include"clsShowFindUserScreen.h"
#include"clsShowListUserScreen.h"
#include"clsUpdateUserScreen.h"
#include"clsShowDeleteUserScreen.h"
#include"clsAddUserScreen.h"

using namespace std;

class clsShowManageUser : protected clsScreen
{

    enum _enManageMenuOptions
    {
        eUserList = 1,
        eUserAdd = 2,
        eUserDelete = 3,
        eUserUpdate = 4,
        eUserFind = 5,
        eMainMenu = 6
    };

    static short _ReadManageMenuOption()
    {
        short Number;
        cout << setw(37) << left << " " << "Choose what do you want between [1->6] : ";
        Number = clsInputValidate::ReadIntNumberBetween(1, 6, "Please Enter a number between [1->6] : ");

        return Number;
    }

    static void _ShowUserListScreen()
    {
        //cout << "Show User Will be Here .\n";
        clsShowUserList::ShowAllUserScreen();

    }

    static void _ShowAddUserScreen()
    {
        //cout << "Show Add User Will be Here .\n";
        clsAddNewUser::AddUser();
    }

    static void _ShowDeleteUserScreen()
    {
        //cout << "Show Delete User Will be Here .\n";
        clsDeleteUserScreen::ShowDeleteUserScreen();
    }

    static void _ShowUpdateUserScreen()
    {
        //cout << "Show Update User Will be Here .\n";
        clsUpdateUser::ShowUpdateUserScreen();
    }

    static void _ShowFindUserScreen()
    {
        //cout << "Show Find User Will be Here .\n";
        clsShowFindUserScreen::FindUser();
    }

    static void _GoBacktoManageMenu()
    {
        cout << setw(37) << left << "\nPress Any Key to back a Manage Menu...";
        system("pause>0");

        ShowManageUserMenu();
    }

    static void _PerfromManageMenuOption(_enManageMenuOptions Option)
    {
        switch (Option)
        {
        case _enManageMenuOptions::eUserList:
        {
            system("cls");
            _ShowUserListScreen();
            _GoBacktoManageMenu();
            break;
        }
        case _enManageMenuOptions::eUserAdd:
        {
            system("cls");
            _ShowAddUserScreen();
            _GoBacktoManageMenu();
            break;
        }
        case _enManageMenuOptions::eUserDelete:
        {
            system("cls");
            _ShowDeleteUserScreen();
            _GoBacktoManageMenu();
            break;
        }
        case _enManageMenuOptions::eUserUpdate:
        {
            system("cls");
            _ShowUpdateUserScreen();
            _GoBacktoManageMenu();
            break;
        }
        case _enManageMenuOptions::eUserFind:
        {
            system("cls");
            _ShowFindUserScreen();
            _GoBacktoManageMenu();
            break;
        }
        case _enManageMenuOptions::eMainMenu:
        {
        }
        }
    }

public:
    static void ShowManageUserMenu()
    {

        if(!CheckAccessRight(clsUser::enPermission::ManageUser))
        {
            return;
        }

        system("cls");
        _DrawScreenRecord("Manage User Screen");
        cout << setw(37) << left << " " << "===========================================\n";
        cout << setw(37) << left << " " << "\t\tManage Menu Screen\n";
        cout << setw(37) << left << " " << "===========================================\n";
        cout << setw(37) << left << " " << "\t[1] Show User List.\n";
        cout << setw(37) << left << " " << "\t[2] Add New User.\n";
        cout << setw(37) << left << " " << "\t[3] Delete User.\n";
        cout << setw(37) << left << " " << "\t[4] Update User Info.\n";
        cout << setw(37) << left << " " << "\t[5] Find User.\n";
        cout << setw(37) << left << " " << "\t[6] MainMenu.\n";
        cout << setw(37) << left << " " << "===========================================\n";
        _PerfromManageMenuOption((_enManageMenuOptions)_ReadManageMenuOption());
    }
};
