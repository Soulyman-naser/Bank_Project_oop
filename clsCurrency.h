#pragma once
#include <iostream>
#include "clsString.h"
#include <vector>
#include <fstream>

using namespace std;

class clsCurrency
{
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1
    };
    enMode _Mode;
    string _Country;
    string _CurrencyCode;
    string _CurrencyName;
    float _Rate;

    static clsCurrency _ConvertLineToCurrencyObject(string Line, string Separetor = "#//#")
    {
        vector<string> _vCurrency = clsString::Split(Line, Separetor);

        return clsCurrency(enMode::UpdateMode, _vCurrency[0], _vCurrency[1], _vCurrency[2], stof(_vCurrency[3]));
    }

    static string _ConvertCurrencyObjectToLineRecord(clsCurrency Currency, string Separetor = "#//#")
    {
        string CurrencyRecord = "";
        CurrencyRecord += Currency._Country + Separetor;
        CurrencyRecord += Currency._CurrencyCode + Separetor;
        CurrencyRecord += Currency._CurrencyName + Separetor;
        CurrencyRecord += to_string(Currency._Rate);

        return CurrencyRecord;
    }

    static vector<clsCurrency> _LoadCurrencyDataFromFile()
    {
        vector<clsCurrency> _vCurrency;
        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
                _vCurrency.push_back(Currency);
            }
            MyFile.close();
        }
        return _vCurrency;
    }

    static vector<clsCurrency> _SaveCurrencyDataToFile(vector<clsCurrency> vCurrency)
    {
        fstream MyFile;
        MyFile.open("Currencies.txt", ios::out);
        if (MyFile.is_open())
        {
            string Line;
            for (const clsCurrency &C : vCurrency)
            {

                Line = _ConvertCurrencyObjectToLineRecord(C);
                MyFile << Line << endl;
            }
            MyFile.close();
        }
        return vCurrency;
    }

    void _Update()
    {
        vector<clsCurrency> vCurrency = _LoadCurrencyDataFromFile();

        for (clsCurrency &C : vCurrency)
        {
            if (C.GetCurrencyCode() == GetCurrencyCode())
            {
                C = *this;
                break;
            }
        }
        _SaveCurrencyDataToFile(vCurrency);
    }

    static clsCurrency _GetEmpty()
    {
        return clsCurrency(enMode::EmptyMode, "", "", "", 0);
    }

public:
    clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
    {
        _Mode = Mode;
        _Country = Country;
        _CurrencyCode = CurrencyCode;
        _CurrencyName = CurrencyName;
        _Rate = Rate;
    }

    string GetCountry()
    {
        return _Country;
    }

    string GetCurrencyCode()
    {
        return _CurrencyCode;
    }

    string GetCurrencyName()
    {
        return _CurrencyName;
    }

    float GetRate()
    {
        return _Rate;
    }

    void UpdateRate(float NewRate)
    {
        _Rate=NewRate;
        _Update();
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    static clsCurrency GetCurrencyObjectEmpty()
    {
        return _GetEmpty();
    }

    static clsCurrency FindByCountry(string Country)
    {
        Country=clsString::UpperAllString(Country);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
                if (clsString::UpperAllString(Currency._Country) == Country)
                {
                    MyFile.close();
                    return Currency;
                }
            }
            MyFile.close();
        }
        return _GetEmpty();
    }

    static clsCurrency FindByCode(string CurrencyCode)
    {
        CurrencyCode=clsString::UpperAllString(CurrencyCode);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
                if (Currency._CurrencyCode == CurrencyCode)
                {
                    MyFile.close();
                    return Currency;
                }
            }
            MyFile.close();
        }
        return _GetEmpty();
    }

    static bool IsCurrencyExist(string CurrencyCode)
    {
        clsCurrency C1=FindByCode(CurrencyCode);
        return (!C1.IsEmpty());
    }

    static vector<clsCurrency> GetAllUSDCurrency()
    {
        return _LoadCurrencyDataFromFile();
    }

    float ConvertToUSD(float Amount)
    {
        return (float)(Amount/GetRate());
    }

    float ConvertToOtherCurrency(float Amount,clsCurrency Currency)
    {
        float AmountInUSD=ConvertToUSD(Amount);

        if(Currency.GetCurrencyCode()=="USD")
        {
            return AmountInUSD;
        }
        return (float)(AmountInUSD*Currency.GetRate());
    }
};