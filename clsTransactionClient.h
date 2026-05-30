#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsMainScreen.h"
#include <iomanip>
#include "clsInputValidate.h"
#include "clsDepositScreen.h"
#include "clsWithDrawScreen.h"
#include "clsShowTotalBalance.h"
#include "clsTransferScreen.h"
#include"clsShowDataTransferScreen.h"

class clsTransaction : protected clsScreen
{
private:
    enum _enTransactionMenuOption
    {
        eDeposit = 1,
        eWithdraw = 2,
        eTotalBalance = 3,
        eTransfer = 4,
        eTransferLOg=5,
        eMainMenue = 6
    };

    static short _ReadTransactionMenuOption()
    {
        cout << "Choose what do you want to do? [1 to 6] : ";
        short Number = clsInputValidate::ReadIntNumberBetween(1, 6, "Enter a number between [1,6]");

        return Number;
    }

    static void _ShowDepositScreen()
    {
        // cout << setw(37) << left << " " << " Deposit Balance Will be Add \n";
        clsDeposit::ShowDepositClientScreen();
    }

    static void _ShowWithDrawScreen()
    {
        // cout << setw(37) << left << " " << " WithDraw Balance Will be Add \n";
        clsWhithDraw::ShowWithDrawClientScreen();
    }

    static void _ShowTotalBalanceScreen()
    {
        // cout << setw(37) << left << " " << " Total Balance Will be Add \n";
        clsShowTotalBalance::ShowTotalBalance();
    }

    static void GoBackToTransactionMenu()
    {

        cout << "\n\nPress any key to go back to Transaction Menue...";
        system("pause>0");

        ShowTransactionMenu();
    }

    static void _ShowTransferLogScreen()
    {
        clsShowTransferScreen::ShowAllTransferLoginScreen();
    }

    static void _ShowTransferScreen()
    {
        //cout << setw(37) << left << " " << "Transfar Screen Will be add\n";
        clsTransfer::ShowTransferScreen();
    }

    static void _PerformTransactionOption(_enTransactionMenuOption Option)
    {
        switch (Option)
        {
        case _enTransactionMenuOption::eDeposit:
        {
            system("cls");
            _ShowDepositScreen();
            GoBackToTransactionMenu();
            break;
        }
        case _enTransactionMenuOption::eWithdraw:
        {
            system("cls");
            _ShowWithDrawScreen();
            GoBackToTransactionMenu();
            break;
        }
        case _enTransactionMenuOption::eTotalBalance:
        {
            system("cls");
            _ShowTotalBalanceScreen();
            GoBackToTransactionMenu();
            break;
        }
        case _enTransactionMenuOption::eTransfer:
        {
            system("cls");
            _ShowTransferScreen();
            GoBackToTransactionMenu();
            break;
        }
        case _enTransactionMenuOption::eTransferLOg:
        {
            system("cls");
            _ShowTransferLogScreen();
            GoBackToTransactionMenu();
            break;
        }

        case _enTransactionMenuOption::eMainMenue:
        {
        }
        }
    }

public:
    static void ShowTransactionMenu()
    {
        if (!CheckAccessRight(clsUser::enPermission::TransactionClient))
        {
            return;
        }

        system("cls");
        _DrawScreenRecord("Transaction Screen");
        cout << setw(37) << left << " " << "===========================================\n";
        cout << setw(37) << left << " " << "\tTransaction Menue Screen\n";
        cout << setw(37) << left << " " << "===========================================\n";
        cout << setw(37) << left << " " << "\t[1] Deposit Client.\n";
        cout << setw(37) << left << " " << "\t[2] Withdraw Client.\n";
        cout << setw(37) << left << " " << "\t[3] Total Balance.\n";
        cout << setw(37) << left << " " << "\t[4] Transfer Account.\n";
        cout << setw(37) << left << " " << "\t[5] Transfer Log.\n";
        cout << setw(37) << left << " " << "\t[6] Main Menue.\n";
        cout << setw(37) << left << " " << "===========================================\n";
        _PerformTransactionOption((_enTransactionMenuOption)_ReadTransactionMenuOption());
    }
};