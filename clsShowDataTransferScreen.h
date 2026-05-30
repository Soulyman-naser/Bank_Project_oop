#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"

class clsShowTransferScreen : protected clsScreen
{
    static void _PrintDataTransferRecord(clsBankClient::stTransferLog stData)
    {
        cout << "| " << setw(20) << left << stData.Date;
        cout << "| " << setw(15) << left << stData.AccountFrom;
        cout << "| " << setw(13) << left << stData.AccountTo;
        cout << "| " << setw(10) << left << stData.Amount;
        cout << "| " << setw(16) << left << stData.BalanceFrom;
        cout << "| " << setw(15) << left << stData.BalanceTo;
        cout << "| " << setw(15) << left << stData.UserName;
    }

public:
    static void ShowAllTransferLoginScreen()
    {

        vector<clsBankClient::stTransferLog> vTransferLogin = clsBankClient::GetLoginTransferList();

        string SubTitle = " (" + to_string(vTransferLogin.size()) + ") Record(s).";
        _DrawScreenRecord("Transfer ListScreen", SubTitle);
        cout << "\n_______________________________________________________";
        cout << "_________________________________________________________\n"
             << endl;
        cout << "| " << left << setw(20) << "Data/Time";
        cout << "| " << left << setw(15) << "Acc.Number From";
        cout << "| " << left << setw(13) << "Acc.Number To";
        cout << "| " << left << setw(10) << "Amount";
        cout << "| " << left << setw(16) << "Acc.Balance From";
        cout << "| " << left << setw(15) << "Acc.Balance To";
        cout << "| " << left << setw(15) << "User Name";
        cout << "\n_______________________________________________________";
        cout << "_________________________________________________________\n"
             << endl;

        if (vTransferLogin.size() == 0)

            cout << "\t\t\t\tNo User Available In the System!";

        else
            for (const clsBankClient::stTransferLog &TransferLog : vTransferLogin)
            {

                _PrintDataTransferRecord(TransferLog);
                cout << endl;
            }

        cout << "\n_______________________________________________________";
        cout << "_________________________________________________________\n"
             << endl;
    }
};