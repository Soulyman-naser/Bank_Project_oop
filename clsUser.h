#pragma once
#include <iostream>
#include "clsString.h"
#include "clsUtil.h"
#include "clsPerson.h"
#include "clsDate.h"
#include <vector>
#include <fstream>

using namespace std;

class clsUser : public clsPerson
{
    public:
    struct stLoginRegister
    {
        string _Date;
        string _UserName;
        string _Passwords;
        int _Permissions;
    };
    private:

    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddUser = 2
    };

    enMode _Mode;
    string _AccountName;
    string _Password;
    int _permission;
    bool _MarkForDelete = false;

    static clsUser _ConvertLineRecordToObjectUser(string Line, string Separator = "#//#")
    {

        vector<string> vUser = clsString::Split(Line, Separator);

        return clsUser(enMode::UpdateMode, vUser[0], vUser[1], vUser[2], vUser[3], vUser[4], clsUtil::DecryptText(vUser[5],5), stoi(vUser[6]));
    }

    static string _ConvertObjectUserToLineRecord(clsUser User, string Separator = "#//#")
    {
        string RecordUser = "";
        RecordUser += User.FirstName() + Separator;
        RecordUser += User.LastName() + Separator;
        RecordUser += User.Email() + Separator;
        RecordUser += User.Phone() + Separator;
        RecordUser += User._AccountName + Separator;
        RecordUser += clsUtil::EncryptText(User._Password,5) + Separator;
        RecordUser += to_string(User._permission);

        return RecordUser;
    }

    static void _SaveUSerDateToFile(vector<clsUser> vUser)
    {
        fstream MyFile;
        MyFile.open("User.txt", ios::out);

        if (MyFile.is_open())
        {
            string Line;
            for (clsUser &User : vUser)
            {
                if (User._MarkForDelete == false)
                {
                    Line = _ConvertObjectUserToLineRecord(User);
                    MyFile << Line << endl;
                }
            }
            MyFile.close();
        }
    }

    static vector<clsUser> _LoadDataUserFromFile()
    {
        vector<clsUser> _vUser;
        fstream MyFile;
        MyFile.open("User.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLineRecordToObjectUser(Line);
                _vUser.push_back(User);
            }
            MyFile.close();
        }
        return _vUser;
    }

    void _Update()
    {
        vector<clsUser> _vUser = _LoadDataUserFromFile();

        for (clsUser &User : _vUser)
        {
            if (User.AccountName() == _AccountName)
            {
                User = *this;
                break;
            }
        }
        _SaveUSerDateToFile(_vUser);
    }

    void _AddNewUser()
    {
        vector<clsUser> _vUser = _LoadDataUserFromFile();
        clsUser User = *this;
        _vUser.push_back(User);
        _SaveUSerDateToFile(_vUser);
    }

    static clsUser _GetEmptyUser()
    {
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    string _prepareLogInrecord(string Separator = "#//#")
    {
        string RecordData = "";
        RecordData += clsDate::GetSystemDate() + Separator;
        RecordData += AccountName() + Separator;
        RecordData += clsUtil::EncryptText(Password(),5) + Separator;
        RecordData += to_string(Permission());

        return RecordData;
    }

    static stLoginRegister _ConvertLineDataLOginToStruct(string Line, string Separator = "#//#")
    {
        vector<string> _vDateLogIn = clsString::Split(Line, Separator);
        stLoginRegister Login;
        Login._Date = _vDateLogIn[0];
        Login._UserName = _vDateLogIn[1];
        Login._Passwords = clsUtil::DecryptText(_vDateLogIn[2],5);
        Login._Permissions = stoi(_vDateLogIn[3]);

        return Login;
    }

public:

    enum enPermission
    {
        All = -1,
        ShowClient = 1,
        AddClient = 2,
        DeleteClient = 4,
        UpdateClient = 8,
        FindClient = 16,
        TransactionClient = 32,
        ManageUser = 64,
        eLoginRegister = 128,
        eCurrencyExchange=256

    };

    clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone,
            string AccountName, string Password, int Permission) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountName = AccountName;
        _permission = Permission;
        _Password = Password;
    }

    void SetAccountName(string AccountName)
    {
        _AccountName = AccountName;
    }

    string AccountName()
    {
        return _AccountName;
    }

    void SetPassword(string Password)
    {
        _Password = Password;
    }

    string Password()
    {
        return _Password;
    }

    void SetPermissions(int Permissions)
    {
        _permission = Permissions;
    }

    int Permission()
    {
        return _permission;
    }

    bool IsEmpty()
    {
        return _Mode == enMode::EmptyMode;
    }

    static clsUser Find(string AccountName, string Password = "")
    {

        fstream MyFile;
        MyFile.open("User.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLineRecordToObjectUser(Line);
                if ((User.AccountName() == AccountName) && ((Password == "") ? true : User.Password() == Password))
                {
                    return User;
                    MyFile.close();
                }
            }
            return _GetEmptyUser();
            MyFile.close();
        }
    }

    static bool IsUserExist(string AccountName)
    {
        clsUser User = Find(AccountName);
        return (!User.IsEmpty());
    }

    static vector<clsUser> GetUserInfo()
    {
        return _LoadDataUserFromFile();
    }

    bool DeleteUser()
    {
        vector<clsUser> _vUser = GetUserInfo();

        for (clsUser &User : _vUser)
        {
            if (User.AccountName() == AccountName() && AccountName() != "Admin")
            {
                User._MarkForDelete = true;
            }
        }
        _SaveUSerDateToFile(_vUser);
        *this = _GetEmptyUser();
        return true;
    }

    static clsUser GetAddNewUser(string AccountName)
    {
        return clsUser(enMode::AddUser, "", "", "", "", AccountName, "", 0);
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
            _GetEmptyUser();
            return enSaveResult::SvFailedEmptyObject;
        }
        case enMode::UpdateMode:
        {
            _Update();
            return enSaveResult::SvSucceeded;
        }
        case enMode::AddUser:
        {
            if (IsUserExist(AccountName()))
            {
                return enSaveResult::SvFailedBecIsExist;
            }
            else
            {
                _AddNewUser();
                _Mode = enMode::UpdateMode;
                return enSaveResult::SvSucceeded;
            }
        }
        }
    }

    bool CheckAccessPermissions(enPermission Permissions)
    {
        if (this->Permission() == enPermission::All)
        {
            return true;
        }
        if ((Permissions & this->Permission()) == Permissions)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    void LogIngegister()
    {
        string Line = _prepareLogInrecord();
        fstream MyFile;
        MyFile.open("UserRegister.txt", ios::app);
        if (MyFile.is_open())
        {

            MyFile << Line << endl;
            MyFile.close();
        }
    }

    static vector<stLoginRegister> GetLoginRegisterList()
    {
        vector<stLoginRegister> _vLogin;
        fstream MyFile;
        MyFile.open("UserRegister.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                stLoginRegister UserLogin = _ConvertLineDataLOginToStruct(Line);
                _vLogin.push_back(UserLogin);
            }
            MyFile.close();
        }
        return _vLogin;
    }
};