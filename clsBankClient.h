#pragma once
#include <iostream>
#include <vector>
#include "clsPerson.h"
#include "clsString.h"
#include <fstream>
#include <iomanip>
#include"clsDate.h"

using namespace std;

class clsBankClient : public clsPerson
{
public:

    struct stTransferLog
    {
        string Date;
        string AccountFrom;
        string AccountTo;
        float Amount;
        float BalanceFrom;
        float BalanceTo;
        string UserName;
    };

private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddClinet = 2
    };

    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkForDelete = false;

    static clsBankClient _ConvertLineToClientObject(string Line, string Separator = "#//#")
    {
        vector<string> vString = clsString::Split(Line, Separator);
        return clsBankClient(enMode::UpdateMode, vString[0], vString[1], vString[2],
                             vString[3], vString[4], vString[5], stoi(vString[6]));
    }

    static string _ConvertClientObjectToLine(clsBankClient Client, string Separator = "#//#")
    {
        string RecordToLine = "";
        RecordToLine += Client.FirstName() + Separator;
        RecordToLine += Client.LastName() + Separator;
        RecordToLine += Client.Email() + Separator;
        RecordToLine += Client.Phone() + Separator;
        RecordToLine += Client.AccountNumber() + Separator;
        RecordToLine += Client.PinCode() + Separator;
        RecordToLine += to_string(Client.AccountBalance());

        return RecordToLine;
    }

    static vector<clsBankClient> _LoadDataFromFile()
    {
        vector<clsBankClient> _vClient;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line);
                _vClient.push_back(Client);
            }
            MyFile.close();
        }
        return _vClient;
    }

    void _AddNew()
    {
        _AddClientToFile(_ConvertClientObjectToLine(*this));
    }

    void _AddClientToFile(string DataLine)
    {
        fstream MyFile;
        vector<clsBankClient> _vClient;
        MyFile.open("Clients.txt", ios::app);
        string Line;
        if (MyFile.is_open())
        {

            MyFile << DataLine << endl;
        }
    }

    static vector<clsBankClient> _SaveClientsDataToFile(vector<clsBankClient> vClient)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);
        if (MyFile.is_open())
        {
            string Line;
            for (const clsBankClient &C : vClient)
            {
                if (C._MarkForDelete == false)
                {
                    Line = _ConvertClientObjectToLine(C);
                    MyFile << Line << endl;
                }
            }
            MyFile.close();
        }
        return vClient;
    }

    void _Update()
    {
        vector<clsBankClient> vClients = _LoadDataFromFile();

        for (clsBankClient &C : vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }
        }
        _SaveClientsDataToFile(vClients);
    }

    static clsBankClient _GetEmpty()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    string _PrepareTranferRecord(float Amount, clsBankClient Client1,string UserName ,string Separetor = "#//#")
    {
        string TransferRecord = "";
        TransferRecord += clsDate::GetSystemDate() + Separetor;
        TransferRecord += AccountNumber() + Separetor;
        TransferRecord += Client1.AccountNumber() + Separetor;
        TransferRecord += to_string(Amount) + Separetor;
        TransferRecord += to_string(AccountBalance()) + Separetor;
        TransferRecord += to_string(Client1.AccountBalance()) + Separetor;
        TransferRecord += UserName;

        return TransferRecord;
    }

    void _RegisterTransferLog(float Amount, clsBankClient Client,string UserName)
    {
        string Line = _PrepareTranferRecord(Amount, Client,UserName);
        fstream MyFile;
        MyFile.open("Transfer.txt", ios::app);

        if (MyFile.is_open())
        {
            MyFile << Line << endl;
            MyFile.close();
        }
    }

    static stTransferLog _ConvertRecordDataToStruct(string Line,string Separetor="#//#")
    {
        vector<string> _vData=clsString::Split(Line,Separetor);
        stTransferLog DataLog;

        DataLog.Date=_vData[0];
        DataLog.AccountFrom=_vData[1];
        DataLog.AccountTo=_vData[2];
        DataLog.Amount=stoi(_vData[3]);
        DataLog.BalanceFrom=stoi(_vData[4]);
        DataLog.BalanceTo=stoi(_vData[5]);
        DataLog.UserName=_vData[6];

        return DataLog;
    }

public:
    clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
                  string AccountNumber, string PinCode, float AccountBalance)
        : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountBalance = AccountBalance;
        _PinCode = PinCode;
        _AccountNumber = AccountNumber;
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    string AccountNumber()
    {
        return _AccountNumber;
    }

    void SetAccountBalance(float Balance)
    {
        _AccountBalance = Balance;
    }

    float AccountBalance()
    {
        return _AccountBalance;
    }

    void SetPinCode(string PinCode)
    {

        _PinCode = PinCode;
    }

    string PinCode()
    {
        return _PinCode;
    }

    static clsBankClient Find(string AccountNumber, string PinCode = "")
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line);
                if ((Client._AccountNumber == AccountNumber) && ((PinCode == "") ? true : PinCode == Client._PinCode))
                {
                    MyFile.close();
                    return Client;
                }
            }
            MyFile.close();
        }
        return _GetEmpty();
    }

    static bool IsClientExist(string AccountNumber)
    {
        clsBankClient Client = Find(AccountNumber);
        return (!Client.IsEmpty());
    }

    static clsBankClient GetAddNewClient(string AccountNumber)
    {
        return clsBankClient(enMode::AddClinet, "", "", "", "", AccountNumber, "", 0);
    }

    bool DeleteClient()
    {
        vector<clsBankClient> vClient = _LoadDataFromFile();

        for (clsBankClient &C : vClient)
        {
            if (C.AccountNumber() == _AccountNumber)
            {
                C._MarkForDelete = true;
                break;
            }
        }
        _SaveClientsDataToFile(vClient);

        *this = _GetEmpty();
        return true;
    }

    static vector<clsBankClient> GetClientInfo()
    {
        return _LoadDataFromFile();
    }

    static float GetTotalBalance()
    {
        float TotalBalance = 0;
        vector<clsBankClient> vClient = _LoadDataFromFile();

        for (clsBankClient &C : vClient)
        {
            TotalBalance += C.AccountBalance();
        }
        return TotalBalance;
    }

    void Deposit(double Amount)
    {
        _AccountBalance += Amount;
        Save();
    }

    bool WithDraw(double Amount)
    {
        if (Amount > _AccountBalance)
        {
            return false;
        }
        else
        {
            _AccountBalance -= Amount;
            Save();
            return true;
        }
    }

    bool Transfer(float Amount, clsBankClient &DestinationClient,string UserName)
    {
        if (Amount > _AccountBalance || _AccountNumber == DestinationClient.AccountNumber())
        {
            return false;
        }
        WithDraw(Amount);
        DestinationClient.Deposit(Amount);
        _RegisterTransferLog(Amount, DestinationClient,UserName);
        return true;
    }

    enum enSaveResult
    {
        SvFailedEmptyObject = 0,
        SvSucceeded = 1,
        SvFailedBecIsExist = 2
    };

    enSaveResult Save()
    {

        switch (_Mode)
        {
        case enMode::EmptyMode:
        {
            return enSaveResult::SvFailedEmptyObject;
        }
        case enMode::UpdateMode:
        {
            _Update();
            return enSaveResult::SvSucceeded;
        }
        case enMode::AddClinet:
        {
            if (IsClientExist(AccountNumber()))
            {
                return enSaveResult::SvFailedBecIsExist;
            }
            else
            {
                _AddNew();
                _Mode = enMode::UpdateMode;
                return enSaveResult::SvSucceeded;
            }
        }
        }
    }
    static vector<stTransferLog> GetLoginTransferList()
    {
        vector<stTransferLog> _vTransfer;
        fstream MyFile;
        MyFile.open("Transfer.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                stTransferLog ClientTransfer = _ConvertRecordDataToStruct(Line);
                _vTransfer.push_back(ClientTransfer);
            }
            MyFile.close();
        }
        return _vTransfer;
    }
};