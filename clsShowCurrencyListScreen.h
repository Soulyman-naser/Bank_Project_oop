#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"

using namespace std;

class clsShowCurrencyList : protected clsScreen
{
    static void _PrintCurrencyRecordLine(clsCurrency Currency)
    {

        cout << "| " << setw(30) << left << Currency.GetCountry();
        cout << "| " << setw(16) << left << Currency.GetCurrencyCode();
        cout << "| " << setw(40) << left << Currency.GetCurrencyName();
        cout << "| " << setw(15) << left << Currency.GetRate();
    }

public:
    static void ShowAllCurrencyScreen()
    {

        vector<clsCurrency> vCurrency = clsCurrency::GetAllUSDCurrency();

        string SubTitle = " (" + to_string(vCurrency.size()) + ") Currency.";
        _DrawScreenRecord("\tCurrency List Screen", SubTitle);
        
        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;
        cout << "| " << left << setw(30) << "Country";
        cout << "| " << left << setw(16) << "Currency Code";
        cout << "| " << left << setw(40) << "Currency Name";
        cout << "| " << left << setw(15) << "Rate/(1$)";
        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;

        if (vCurrency.size() == 0)

            cout << "\t\t\t\tNo Clients Available In the System!";

        else
            for (const clsCurrency &Currency : vCurrency)
            {

                _PrintCurrencyRecordLine(Currency);
                cout << endl;
            }

        cout << "\n_______________________________________________________";
        cout << "_________________________________________________\n"
             << endl;
    }
};