#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include"clsShowFindCurrencyScreen.h"
#include"clsShowCurrencyListScreen.h"
#include"clsShowUpdateCurrencyRateScreen.h"
#include"clsShowCurrencyCalculotionScreen.h"

using namespace std;

class clsShowCurrency : protected clsScreen
{
    enum _enCurrencyMenuOptions
    {
        eShowList = 1,
        eFindCurrency = 2,
        eUpdateRate = 3,
        eCurrencyCalc = 4,
        eMainMenu = 5
    };

    static short _ReadCurrencyMenuOption()
    {
        short Number;
        cout << setw(37) << left << " " << "Choose what do you want between [1->5] : ";
        Number = clsInputValidate::ReadIntNumberBetween(1, 6, "Please Enter a number between [1->5] : ");

        return Number;
    }

    static void _ShowCurrencyListScreen()
    {
        //cout << "Show Currency list Will be Here .\n";
        clsShowCurrencyList::ShowAllCurrencyScreen();
    }

    static void _ShowFindCurrencyScreen()
    {
        //cout << "Show Find Currency Will be Here .\n";
        clsShowFindScreen::ShowFindCurrencyScreen();
    }

    static void _ShowUpdateCurrencyScreen()
    {
        //cout << "Show Update Cuurency Will be Here .\n";
        clsShowUpdateCurrencyRate::ShowUpdateRate();
    }

    static void _ShowCurrencyCalculator()
    {
        //cout << "Show Cuurency Calculator Will be Here .\n";
        clsShowCurrencyCalculote::ShowCurrencyCalculote();
    }

    static void _GoBacktoCurrencyMenu()
    {
        cout << setw(37) << left << "\nPress Any Key to back a Currency Menu...";
        system("pause>0");

        ShowCurrencyMenu();
    }

    static void _PerfromCurrencyMenuOption(_enCurrencyMenuOptions Option)
    {
        switch (Option)
        {
        case _enCurrencyMenuOptions::eShowList:
        {
            system("cls");
            _ShowCurrencyListScreen();
            _GoBacktoCurrencyMenu();
            break;
        }
        case _enCurrencyMenuOptions::eFindCurrency:
        {
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBacktoCurrencyMenu();
            break;
        }
        case _enCurrencyMenuOptions::eUpdateRate:
        {
            system("cls");
            _ShowUpdateCurrencyScreen();
            _GoBacktoCurrencyMenu();
            break;
        }
        case _enCurrencyMenuOptions::eCurrencyCalc:
        {
            system("cls");
            _ShowCurrencyCalculator();
            _GoBacktoCurrencyMenu();
            break;
        }
        case _enCurrencyMenuOptions::eMainMenu:
        {
        }
        }
    }

public:
    static void ShowCurrencyMenu()
    {

        if(!CheckAccessRight(clsUser::enPermission::eCurrencyExchange))
        {
            return;
        }

        system("cls");
        _DrawScreenRecord("Currency Exchange Main Screen");
        cout << setw(37) << left << " " << "===========================================\n";
        cout << setw(37) << left << " " << "\t\tCurrency Exchange Menu\n";
        cout << setw(37) << left << " " << "===========================================\n";
        cout << setw(37) << left << " " << "\t[1] Show Currency List.\n";
        cout << setw(37) << left << " " << "\t[2] Find Currency.\n";
        cout << setw(37) << left << " " << "\t[3] Update Rate.\n";
        cout << setw(37) << left << " " << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << " " << "\t[5] MainMenu.\n";
        cout << setw(37) << left << " " << "===========================================\n";
        _PerfromCurrencyMenuOption((_enCurrencyMenuOptions)_ReadCurrencyMenuOption());
    }
};