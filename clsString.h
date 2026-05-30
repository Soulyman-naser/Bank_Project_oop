#pragma once
#include <iostream>
#include <vector>
using namespace std;
class clsString
{
private:
    string _Value;

    static char InvirtLetterCase(char c)
    {
        return isupper(c) ? tolower(c) : toupper(c);
    }

    static bool IsVowel(char c)
    {
        c = tolower(c);
        return (c == 'a') || (c == 'e') || (c == 'o') || (c == 'u') || (c == 'i');
    }

    static string LowerAllString(string S1)
    {
        for (short i = 0; i < S1.length(); i++)
        {
            S1[i] = tolower(S1[i]);
        }
        return S1;
    }

public:
    clsString()
    {
        _Value = "";
    }

    clsString(string Value)
    {
        _Value = Value;
    }

    void SetValue(string Value)
    {
        _Value = Value;
    }

    string GetValue()
    {
        return _Value;
    }

    static string InvertAllLetterCase(string message)
    {
        for (int i = 0; i < message.length(); i++)
        {
            message[i] = InvirtLetterCase(message[i]);
        }
        return message;
    }

    string InvertAllLetterCase()
    {
        return InvertAllLetterCase(_Value);
    }

    static int CountUpperCase(string message)
    {

        int countupper = 0;
        for (int i = 0; i < message.length(); i++)
        {
            if (isupper(message[i]))
            {
                countupper++;
            }
        }
        return countupper;
    }

    int CountUpperCase()
    {
        return CountUpperCase(_Value);
    }

    static int CountLowerCase(string message)
    {
        int countlower = 0;
        for (int i = 0; i < message.length(); i++)
        {
            if (islower(message[i]))
            {
                countlower++;
            }
        }
        return countlower;
    }

    int CountLowerCase()
    {
        return CountLowerCase(_Value);
    }

    static short CountOfLetter(string message, char c, bool Matchcase = true)
    {
        int count = 0;
        for (int i = 0; i < message.length(); i++)
        {
            if (Matchcase)
            {
                if (message[i] == c)
                {
                    count++;
                }
            }
            else if (tolower(message[i]) == tolower(c))
                count++;
        }
        return count;
    }

    short CountOfLetter(char c, bool Matchcase = true)
    {
        return CountOfLetter(_Value, c);
    }

    static int CountVowelCase(string s)
    {
        int count = 0;
        for (int i = 0; i < s.length(); i++)
        {
            if (IsVowel(s[i]))
            {
                count++;
            }
        }
        return count;
    }

    int CountVowelCase()
    {
        return CountVowelCase(_Value);
    }
    /*---------------------------------------------------------*/
    /*---------------------------------------------------------*/
    /*---------------------------------------------------------*/
    static void PrintVowels(string s)
    {
        for (int i = 0; i < s.length(); i++)
        {
            if (IsVowel(s[i]))
            {
                cout << s[i] << "     ";
            }
        }
    }

    void PrintVowels()
    {
        return PrintVowels(_Value);
    }

    static void PrintEachWordInString(string s)
    {
        string delim = " ";
        int pos = 0;
        string word;
        cout << "Your string words are :\n\n";
        while ((pos = s.find(delim)) != s.npos)
        {
            word = s.substr(0, pos);
            if (word != "")
            {
                cout << word << endl;
            }
            s.erase(0, pos + delim.length());
        }
        if (s != "")
        {
            cout << s << endl;
        }
    }

    void PrintEachWordInString()
    {
        return PrintEachWordInString(_Value);
    }

    static int CountEachWordInString(string s)
    {
        string delim = " ";
        int pos = 0;
        string word;
        int count = 0;

        while ((pos = s.find(delim)) != s.npos)
        {
            word = s.substr(0, pos);
            if (word != "")
            {
                count++;
            }
            s.erase(0, pos + delim.length());
        }
        if (s != "")
        {
            count++;
        }
        return count;
    }

    int CountEachWordInString()
    {
        return CountEachWordInString(_Value);
    }

    static vector<string> Split(string message, string delim)
    {
        vector<string> vString;
        string word ;
        int pos = 0;
        while ((pos = message.find(delim)) != message.npos)
        {
            word = message.substr(0, pos);
            if (word != "")
            {
                vString.push_back(word);
            }
            message.erase(0, pos + delim.length());
        }
        if (message != "")
        {
            vString.push_back(message);
        }
        return vString;
    }

    vector<string> Split(string delim)
    {
        return Split(_Value, delim);
    }

    static string Trimleft(string message)
    {
        char delim = ' ';
        int pos = 0;
        for (int i = 0; i < message.length(); i++)
        {
            if (message[i] != delim)
            {
                pos = i;
                message.erase(0, pos);
                break;
            }
        }
        return message;
    }

    string Trimleft()
    {
        return Trimleft(_Value);
    }

    static string TrimRight(string message)
    {
        char delim = ' ';
        int pos = 0;
        for (int i = message.length() - 1; i > 0; i--)
        {
            if (message[i] != delim)
            {
                pos = i;
                message.erase(pos + 1, message.length() - (pos + 1));
                break;
            }
        }
        return message;
    }

    string TrimRight()
    {
        return TrimRight(_Value);
    }

    static string Trim(string message)
    {
        message = Trimleft(message);
        message = TrimRight(message);
        return message;
    }

    string Trim()
    {
        return Trim(_Value);
    }

    static string JoinFun(vector<string> vString, string delim)
    {
        string line = "";
        for (const string &word : vString)
        {
            line += word + delim;
        }

        return line.substr(0, line.length() - delim.length());
    }
    /*---------------------------------------------------------*/
    /*string JoinFun(vector<string> vString, string delim)*/
    /*---------------------------------------------------------*/

    static string JoinFun(string arr[], short length, string delim)
    {
        string line = "";
        for (int i = 0; i < length; i++)
        {
            line += arr[i] + delim;
        }
        return line.substr(0, line.length() - delim.length());
    }
    /*---------------------------------------------------------*/
    /*string JoinFun(string arr[], short length, string delim)*/
    /*---------------------------------------------------------*/

    static string ReverseWordInString(string S1)
    {
        string S2 = "";
        vector<string> vString;
        vString = Split(S1, " ");
        vector<string>::iterator it = vString.end();
        while (it != vString.begin())
        {
            --it;
            S2 += *it + " ";
        }
        return S2.substr(0, S2.length() - 1);
    }

    string ReverseWordInString()
    {
        return ReverseWordInString(_Value);
    }

    static string ReplaceWordInString(string S1, string ToReplace, string ReplaceTo, bool matchcase = true)
    {
        string S2 = "";
        vector<string> vString;
        vString = Split(S1, " ");
        for (string &s : vString)
        {
            if (matchcase)
            {
                if (s == ToReplace)
                {
                    s = ReplaceTo;
                }
            }
            else
            {
                if (LowerAllString(s) == LowerAllString(ToReplace))
                {
                    s = ReplaceTo;
                }
            }
        }
        return JoinFun(vString, " ");
    }

    string ReplaceWordInString(string ToReplace, string ReplaceTo, bool matchcase = true)
    {
        return ReplaceWordInString(_Value, ToReplace, ReplaceTo, matchcase);
    }

    static string StringWithoutPunc(string s1)
    {
        string s2;
        for (int i = 0; i < s1.length(); i++)
        {
            if (!ispunct(s1[i]))
            {
                s2 += s1[i];
            }
        }
        return s2;
    }

    string StringWithoutPunc()
    {
        return StringWithoutPunc(_Value);
    }

    static string UpperAllString(string S1)
    {
        for (short i = 0; i < S1.length(); i++)
        {
            S1[i] = toupper(S1[i]);
        }
        return S1;
    }
};