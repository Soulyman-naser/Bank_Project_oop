#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsTransactionClient.h"
#include "clsScreen.h"
#include "clsUtil.h"

using namespace std;

class clsShowTotalBalance : protected clsScreen
{
    static void PrintClientRecordBalanceLine(clsBankClient Client)
    {
        cout << "| " << setw(15) << left << Client.AccountNumber();
        cout << "| " << setw(25) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.AccountBalance();
    }

public:
    static void ShowTotalBalance()
    {
        
        
        vector<clsBankClient> vClients = clsBankClient::GetClientInfo();
        string SubTitel="("+to_string(vClients.size())+") Client(s).";
        _DrawScreenRecord("Total Balance SCreen",SubTitel);
        
        cout << "\n_______________________________________________________\n\n";

        cout << "| " << left << setw(15) << "Accout Number";
        cout << "| " << left << setw(25) << "Client Name";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n_______________________________________________________\n\n";

        if (vClients.size() == 0)

            cout << "\t\t\t\tNo Clients Available In the System!";

        else
            for (const clsBankClient &Client : vClients)
            {

                PrintClientRecordBalanceLine(Client);
                cout << endl;
            }

        cout << "\n_______________________________________________________\n\n";

        cout << "\t\t\tTotal Balance is : " << clsBankClient::GetTotalBalance() << endl;
        cout << "\t\t" << clsUtil::NumberToText(clsBankClient::GetTotalBalance()) << endl;
    }
};