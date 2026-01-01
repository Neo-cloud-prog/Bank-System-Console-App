#pragma once
#include<iostream>
#include<string>
#include <vector>
#include <fstream>
#include "../Lib/clsString.h"

class clsCurrency
{
private:
    enum enMode { EmptyMode = 0, UpdateMode = 1 };
    enMode _Mode;
	string _Country;
	string _Code;
	string _Name;
	float _Rate;

    static clsCurrency _ConvertLinetoCurrencyObject(string Line, string Seperator = "#//#")
    {
        vector<string> vCurrencyData;
        vCurrencyData = clsString::Split(Line, Seperator);
        return clsCurrency(enMode::UpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2], stod(vCurrencyData[3]));
    }

    static string _ConverCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
    {
        string stCurrencyRecord = "";
        stCurrencyRecord += Currency.Country() + Seperator;
        stCurrencyRecord += Currency.Code() + Seperator;
        stCurrencyRecord += Currency.Name() + Seperator;
        stCurrencyRecord += to_string(Currency.Rate());
        return stCurrencyRecord;
    }

    static vector <clsCurrency> _LoadCurrenciesDataFromFile()
    {
        vector <clsCurrency> vCurrencys;

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {

                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);

                vCurrencys.push_back(Currency);
            }
            MyFile.close();
        }
        return vCurrencys;
    }

    static void _SaveCurrencyDataToFile(vector <clsCurrency> vCurrencys)
    {
        fstream MyFile;
        MyFile.open("Currencies.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {
            for (clsCurrency Currency : vCurrencys)
            {
                DataLine = _ConverCurrencyObjectToLine(Currency);
                MyFile << DataLine << endl;
            }
            MyFile.close();
        }

    }

    void _Update()
    {
        vector <clsCurrency> _vCurrencys;
        _vCurrencys = _LoadCurrenciesDataFromFile();

        for (clsCurrency& Currency : _vCurrencys)
        {
            if (Currency.Code() == Code())
            {
                Currency = *this;
                break;
            }
        }
        _SaveCurrencyDataToFile(_vCurrencys);
    }

    static clsCurrency _GetEmptyCurrencyObject()
    {
        return clsCurrency(enMode::EmptyMode, "", "", "", 0);
    }
public:
    clsCurrency(enMode Mode,string Country,string Code,string Name,float Rate)
	{
        _Mode = Mode;
        _Country = Country;
        _Code = Code;
        _Name = Name;
        _Rate = Rate;
	}

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    string Country()
    {
        return _Country;
    }
 
    string Code()
    {
        return _Code;
    }
    
    string Name()
    {
        return _Name;
    }
   
    float Rate()
    {
        return _Rate;
    }

    bool UpdateRate(float NewRate)
    {
        if(IsEmpty()) {
            return false;
        }
        _Rate = NewRate;
        _Update();
        return true;
    }
    
    static clsCurrency Find(string SearchTerm)
    {
        SearchTerm = clsString::UpperAllString(SearchTerm);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
                if (Currency.Code() == SearchTerm || clsString::UpperAllString(Currency.Country()) == SearchTerm)
                {
                    MyFile.close();
                    return Currency;
                }
            }
            MyFile.close();
        }
        return _GetEmptyCurrencyObject();
    }

    static clsCurrency FindByCode(string CurrencyCode)
    {
        CurrencyCode = clsString::UpperAllString(CurrencyCode);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
                if (Currency.Code() == CurrencyCode)
                {
                    MyFile.close();
                    return Currency;
                }
            }
            MyFile.close();
        }
        return _GetEmptyCurrencyObject();
    }

    static clsCurrency FindByCountry(string Country)
    {
        Country = clsString::UpperAllString(Country);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
                if (clsString::UpperAllString(Currency.Country()) == Country)
                {
                    MyFile.close();
                    return Currency;
                }

            }
            MyFile.close();
        }
        return _GetEmptyCurrencyObject();
    }

    static bool IsCurrencyExist(string CurrencyCode)
    {
        clsCurrency C1 = clsCurrency::FindByCode(CurrencyCode);
        return (!C1.IsEmpty());
    }

    static vector <clsCurrency> GetCurrenciesList()
    {
        return _LoadCurrenciesDataFromFile();
    }

    float ConvertToUSD(float Amount)
    {
        return Amount / Rate();
    }

    float ConvertTo(clsCurrency Currency, float Amount)
    {
        float Result = ConvertToUSD(Amount);
        if(Currency.Code() != "USD") 
        {
            Result *= Currency.Rate();
        }
        return Result;
    }
};