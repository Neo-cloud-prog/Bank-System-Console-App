#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "clsString.h"
#include "clsDate.h"

class clsInputValidate
{
private:
    static bool _IsYesResponse(char Response) 
    {
        return tolower(Response) == 'y';
    }

    static bool _IsNoResponse(char Response) 
    {
        return !_IsYesResponse(Response);
    }
public:
    template<typename T> static bool IsNumberBetween(T Number, T From, T To)
    {
        if (Number >= From && Number <= To)
            return true;
        else
            return false;
    }

    static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
    {
        // Date>=From && Date<=To
        if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)) &&
            (clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To)))
        {
            return true;
        }

        // Date>=To && Date<=From
        if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To)) &&
            (clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)))
        {
            return true;
        }

        return false;
    }

    template<typename T> static T ReadNumber(string ErrorMessage = "Invalid Number, Enter again\n")
    {
        T Number;
        while (!(cin >> Number))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ErrorMessage;
        }
        return Number;
    }

    template<typename T> static short ReadNumberBetween(short From, short To, string ErrorMessage = "Number is not within range, Enter again:\n")
    {
        T Number = ReadNumber<T>();

        while (!IsNumberBetween(Number, From, To))
        {
            cout << ErrorMessage;
            Number = ReadNumber<T>();
        }
        return Number;
    }

    static bool IsValideDate(clsDate Date)
    {
        return clsDate::IsValidDate(Date);
    }

    static string ReadString()
    {
        string S1 = "";
        // Usage of std::ws will extract allthe whitespace character
        getline(cin >> ws, S1);
        return S1;
    }

    static char ReadChar()
    {
        char ch = ' ';
        cin >> ch;
        return ch;
    }

    static bool ReadYesNo(string ErrorMessage = "Please enter 'y' or 'n':\n") 
    {
        char Response = ' ';
        do {
            Response = ReadChar();
            if(_IsYesResponse(Response) || _IsNoResponse(Response)) {
                break;
            } else {
                cout << ErrorMessage;
            }
        } while (true);
        return _IsYesResponse(Response);
    }
};
