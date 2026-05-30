#pragma once
#include <iostream>
#include "clsString.h"
#include "clsDate.h"
#include <limits>
class clsInputValidate
{

public:
    static bool IsNumberBetween(int Number, int From, int To)
    {
        return (Number >= From && Number <= To);
    }

    static bool IsNumberBetween(double Number, double From, double To)
    {
        return (Number >= From && Number <= To);
    }

    template <typename T>
    bool IsNUmberBetween(T Nember, T From, T To)
    {
        return (Number >= From && Number <= To);
    }

    static bool IsDateBetween(clsDate Date, clsDate DateFrom, clsDate DateTo)
    {
        if (clsDate::IsDate1AfterDate2(DateFrom, DateTo))
        {
            clsDate::SwapDates(DateFrom, DateTo);
        }
        return !(clsDate::CompareDates(DateTo, Date) == clsDate::enDateCompare::Before ||
                 clsDate::CompareDates(DateFrom, Date) == clsDate::enDateCompare::After);
    }

    static int ReadIntNumber(string Message)
    {
        int Number;
        cin >> Number;
        while (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << Message;
            cin >> Number;
        }
        return Number;
    }

    static int ReadIntNumberBetween(int From, int To, string Message)
    {
        int Number = ReadIntNumber("\nInvalid Number , Enter again :\n");

        while (!IsNumberBetween(Number, From, To))
        {
            cout << Message;
            Number = ReadIntNumber("\nInvalid Number , Enter again :\n");
        }
        return Number;
    }

    template <typename T>
    T ReadNumber(string Message)
    {
        T Number;
        cin >> Number;
        while (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << Message;
            cin >> Number;
        }
        return Number;
    }

    template<typename T> T ReadIntNumberBetween(T From, T To, string Message)
    {
        T Number = ReadIntNumber("\nInvalid Number , Enter again :\n");

        while (!IsNumberBetween(Number, From, To))
        {
            cout << Message;
            Number = ReadIntNumber("\nInvalid Number , Enter again :\n");
        }
        return Number;
    }

    static float ReadDoubleNumber(string Message)
    {
        float Number;
        cin >> Number;
        while (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << Message;
            cin >> Number;
        }
        return Number;
    }

    static float ReadDoubleNumberBetween(float From, float To, string Message)
    {
        float Number = ReadDoubleNumber("\nInvalid Number , Enter again :\n");

        while (!IsNumberBetween(Number, From, To))
        {
            cout << Message;
            Number = ReadIntNumber("\nInvalid Number , Enter again :\n");
        }
        return Number;
    }

    static string ReadString()
    {
        string S1;
        getline(cin >> ws, S1);
        return S1;
    }

    static bool IsValidDate(clsDate Date)
    {
        clsDate::IsValidDate(Date);
    }
};