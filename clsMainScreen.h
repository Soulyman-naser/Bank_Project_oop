#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsString.h"
#include "clsScreen.h"
#include "clsUser.h"
#include "clsClientListScreen.h"
#include "clsAddClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateCleintScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionClient.h"
#include "clsShowUserManagment.h"
#include "Global.h"
#include "clsShowDataLogInScreen.h"
#include"clsShowCurrencyScreen.h"

using namespace std;

class clsMainScreen : protected clsScreen
{
private:
    enum _enMainMenuOptions
    {
        eListClient = 1,
        eAddClient = 2,
        eDeleteClient = 3,
        eUpdateClient = 4,
        eFindClient = 5,
        eTransaction = 6,
        eManageUser = 7,
        eLogInRegister = 8,
        eCurrencyExChange=9,
        eLogOut = 10
    };

    static void _ShowClientListScreen()
    {
        clsClientListScreen::ShowAllClientsScreen();
    }

    static void _ShowAddClientScreen()
    {
        clsAddclient::AddClients();
    }

    static void _ShowDeleteClientScreen()
    {
        clsDeleteCleint::ShowDeleteCleintsScreen();
    }

    static void _ShowUpdateClientScreen()
    {
        clsUpdateClient::ShowUpdateClientScreen();
    }

    static void _ShowTransactionClientScreen()
    {
        clsTransaction::ShowTransactionMenu();
    }

    static void _ShowFindClientScreen()
    {
        ShowFindClientScreen::FindClientScreen();
    }

    static void _ShowManageUserScreen()
    {
        clsShowManageUser::ShowManageUserMenu();
    }

    static void _ShowCurrencyExchangeScreen()
    {
        clsShowCurrency::ShowCurrencyMenu();
    }

    static void _ShowLogoutScreen()
    {
        // cout << setw(37) << left << "LogOut Will be add \n";
        CurrentUser = clsUser::Find("", "");
    }

    static void _ShowLogInRegister()
    {
        
        clsLogInScreen::ShowAllUSerLoginScreen();

    }

    static void _GoBacktoMainMenu()
    {
        cout << setw(37) << left << "\nPress Any Key to back a Main Menu...";
        system("pause>0");

        ShowMainMenuScreen();
    }

    static short _ReadMainMenuOption()
    {
        short Number;
        cout << setw(37) << left << " " << "Choose what do you want to do? [1 to 10] :";
        Number = clsInputValidate::ReadIntNumberBetween(1, 10, "Enter a number between [1,10] : ");

        return Number;
    }

    static void _PerformMainMenuOption(_enMainMenuOptions Option)
    {
        switch (Option)
        {
        case _enMainMenuOptions::eAddClient:
        {
            system("cls");
            _ShowAddClientScreen();
            _GoBacktoMainMenu();
            break;
        }
        case _enMainMenuOptions::eDeleteClient:
        {
            system("cls");
            _ShowDeleteClientScreen();
            _GoBacktoMainMenu();
            break;
        }
        case _enMainMenuOptions::eFindClient:
        {
            system("cls");
            _ShowFindClientScreen();
            _GoBacktoMainMenu();
            break;
        }
        case _enMainMenuOptions::eListClient:
        {
            system("cls");
            _ShowClientListScreen();
            _GoBacktoMainMenu();
            break;
        }
        case _enMainMenuOptions::eUpdateClient:
        {
            system("cls");
            _ShowUpdateClientScreen();
            _GoBacktoMainMenu();
            break;
        }
        case _enMainMenuOptions::eLogOut:
        {
            system("cls");
            _ShowLogoutScreen();

            break;
        }
        case _enMainMenuOptions::eManageUser:
        {
            system("cls");
            _ShowManageUserScreen();
            _GoBacktoMainMenu();
            break;
        }
        case _enMainMenuOptions::eCurrencyExChange:
        {
            system("cls");
            _ShowCurrencyExchangeScreen();
            _GoBacktoMainMenu();
            break;
        }
        case _enMainMenuOptions::eTransaction:
        {
            system("cls");
            _ShowTransactionClientScreen();
            _GoBacktoMainMenu();
            break;
        }
        case _enMainMenuOptions::eLogInRegister:
        {
            system("cls");
            _ShowLogInRegister();
            _GoBacktoMainMenu();
            break;
        }
        }
    }

public:
    static void ShowMainMenuScreen()
    {

        system("cls");
        _DrawScreenRecord("Main Menu");

        cout << setw(37) << left << " " << "===========================================\n";
        cout << setw(37) << left << " " << "\t\tMain Menu Screen\n";
        cout << setw(37) << left << " " << "===========================================\n";
        cout << setw(37) << left << " " << "\t[1] Show Client List.\n";
        cout << setw(37) << left << " " << "\t[2] Add New Client.\n";
        cout << setw(37) << left << " " << "\t[3] Delete Client.\n";
        cout << setw(37) << left << " " << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << " " << "\t[5] Find Client.\n";
        cout << setw(37) << left << " " << "\t[6] Transaction.\n";
        cout << setw(37) << left << " " << "\t[7] Manage User.\n";
        cout << setw(37) << left << " " << "\t[8] Register LogIn.\n";
        cout << setw(37) << left << " " << "\t[9] Currency Exchange.\n";
        cout << setw(37) << left << " " << "\t[10] Log Out.\n";
        cout << setw(37) << left << " " << "===========================================\n";
        _PerformMainMenuOption((_enMainMenuOptions)_ReadMainMenuOption());
    }
};