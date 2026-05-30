#pragma once

#include <iostream>
#include "clsBankClient.h"
#include <iomanip>
#include"clsScreen.h"


using namespace std;

class clsClientListScreen:protected clsScreen
{
    static void _PrintClientRecordLine(clsBankClient Client)
    {

        cout << "| " << setw(10) << left << Client.AccountNumber();
        cout << "| " << setw(10) << left << Client.PinCode();
        cout << "| " << setw(25) << left << Client.FullName();
        cout << "| " << setw(25) << left << Client.Email();
        cout << "| " << setw(12) << left << Client.Phone();
        cout << "| " << setw(12) << left << Client.AccountBalance();
    }

public:
    static void ShowAllClientsScreen()
    {

        if(!CheckAccessRight(clsUser::enPermission::ShowClient))
        {
            return;
        }

        vector<clsBankClient> vClients = clsBankClient::GetClientInfo();
        
        string SubTitle=" ("+to_string(vClients.size())+") Client(s).";
        _DrawScreenRecord("\tClient List Screen",SubTitle);
        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"<< endl;
        cout << "| " << left << setw(10) << "Account Number";
        cout << "| " << left << setw(10) << "Pin Code";
        cout << "| " << left << setw(25) << "Client Name";
        cout << "| " << left << setw(25) << "Client Email";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;

        if (vClients.size() == 0)

            cout << "\t\t\t\tNo Clients Available In the System!";

        else
            for (const clsBankClient &Client : vClients)
            {

                _PrintClientRecordLine(Client);
                cout << endl;
            }

        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;
    }
};