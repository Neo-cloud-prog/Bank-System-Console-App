#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "../Lib/clsString.h"
#include "../Lib/clsDate.h"
#include "../Lib/clsTime.h"
using namespace std;

class clsBankClient : public clsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 2
    };
    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkedForDeleted = false;

    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vClientData;
        vClientData = clsString::Split(Line, Seperator);
        return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
    }

    static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
    {
        string stClientRecord = "";
        stClientRecord += Client.FirstName() + Seperator;
        stClientRecord += Client.LastName() + Seperator;
        stClientRecord += Client.Email() + Seperator;
        stClientRecord += Client.Phone() + Seperator;
        stClientRecord += Client.AccountNumber() + Seperator;
        stClientRecord += Client.PinCode() + Seperator;
        stClientRecord += to_string(Client.AccountBalance());
        return stClientRecord;
    }

    static vector<clsBankClient> _LoadClientsDataFromFile()
    {

        vector<clsBankClient> vClients;

        fstream MyFile;
        MyFile.open("Data/Clients.txt", ios::in); // read Mode

        if (MyFile.is_open())
        {

            string Line;

            while (getline(MyFile, Line))
            {

                clsBankClient Client = _ConvertLinetoClientObject(Line);

                vClients.push_back(Client);
            }

            MyFile.close();
        }

        return vClients;
    }

    static void _SaveCleintsDataToFile(vector<clsBankClient> vClients)
    {

        fstream MyFile;
        MyFile.open("Data/Clients.txt", ios::out); // overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsBankClient C : vClients)
            {
                if (!C._MarkedForDeleted)
                {
                    DataLine = _ConverClientObjectToLine(C);
                    MyFile << DataLine << endl;
                }
            }

            MyFile.close();
        }
    }

    static void _AddDataLineToFile(string FileName, string stDataLine)
    {
        fstream MyFile;
        MyFile.open(FileName, ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }
    }

    void _Update()
    {
        vector<clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();

        for (clsBankClient &Client : _vClients)
        {
            if (Client.AccountNumber() == AccountNumber())
            {
                Client = *this;
                break;
            }
        }

        _SaveCleintsDataToFile(_vClients);
    }

    void _AddNew()
    {
        _AddDataLineToFile("Data/Clients.txt", _ConverClientObjectToLine(*this));
    }
public:
    clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;
    }

    class clsTransferLog 
    {
    private:
        string _DateTime = clsDate().ToString() + " - " + clsTime().ToString();
        string _SourceAccountNumber = "";
        string _DestinationAccountNumber = "";
        float _Amount = 0;
        float _SourceBalance = 0;
        float _DestinationBalance = 0;
        string _UserName = "";

        static clsTransferLog _ConvertLinetoTransferLogObject(string Line, string Seperator = "#//#")
        {
            vector<string> vTransferLogData;
            vTransferLogData = clsString::Split(Line, Seperator);
            return clsTransferLog(vTransferLogData[1], vTransferLogData[2], stof(vTransferLogData[3]), stof(vTransferLogData[4]), stof(vTransferLogData[5]), vTransferLogData[6]);
        }

        static string _ConvertTransferLogObjectToLine(clsTransferLog TransferLog, string Seperator = "#//#")
        {
            string sTransferLogRecord = "";
            sTransferLogRecord += TransferLog.DateTime() + Seperator;
            sTransferLogRecord += TransferLog.SourceAccountNumber() + Seperator;
            sTransferLogRecord += TransferLog.DestinationAccountNumber() + Seperator;
            sTransferLogRecord += to_string(TransferLog.Amount()) + Seperator;
            sTransferLogRecord += to_string(TransferLog.SourceBalance()) + Seperator;
            sTransferLogRecord += to_string(TransferLog.DestinationBalance()) + Seperator;
            sTransferLogRecord += TransferLog.UserName();
            return sTransferLogRecord;
        }

        static vector<clsTransferLog> _LoadTransferLogDataFromFile()
        {
            vector<clsTransferLog> vTransferLog;

            fstream MyFile;
            MyFile.open("Data/TransferLog.txt", ios::in); // read Mode

            if (MyFile.is_open())
            {

                string Line;

                while (getline(MyFile, Line))
                {

                    clsTransferLog TransferLog = _ConvertLinetoTransferLogObject(Line);

                    vTransferLog.push_back(TransferLog);
                }

                MyFile.close();
            }

            return vTransferLog;
        }
    public:
        clsTransferLog(string SourceAccountNumber, string DestinationAccountNumber, float Amount, float SourceBalance, float DestinationBalance, string UserName)
        {
            _SourceAccountNumber = SourceAccountNumber;
            _DestinationAccountNumber = DestinationAccountNumber;
            _Amount = Amount;
            _SourceBalance = SourceBalance;
            _DestinationBalance = DestinationBalance;
            _UserName = UserName;
        }
        
        string DateTime() 
        {
            return _DateTime;
        }

        string SourceAccountNumber() 
        {
            return _SourceAccountNumber;
        }

        string DestinationAccountNumber() 
        {
            return _DestinationAccountNumber;
        }

        float Amount() 
        {
            return _Amount;
        }

        float SourceBalance() 
        {
            return _SourceBalance;
        }

        float DestinationBalance() 
        {
            return _DestinationBalance;
        }

        string UserName() 
        {
            return _UserName;
        }
    
        void Save() 
        {
            _AddDataLineToFile("Data/TransferLog.txt", _ConvertTransferLogObjectToLine(*this));
        }
    
        static vector<clsTransferLog> List()
        {
            return _LoadTransferLogDataFromFile();
        }
    };
    
    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    string AccountNumber()
    {
        return _AccountNumber;
    }

    void PinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string PinCode()
    {
        return _PinCode;
    }

    void AccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }

    float AccountBalance()
    {
        return _AccountBalance;
    }

    bool MarkedForDeleted()
    {
        return _MarkedForDeleted;
    }

    static clsBankClient Find(string AccountNumber)
    {

        fstream MyFile;
        MyFile.open("Data/Clients.txt", ios::in); // read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }
            }

            MyFile.close();
        }

        return _GetEmptyClientObject();
    }

    static clsBankClient Find(string AccountNumber, string PinCode)
    {
        clsBankClient Client = Find(AccountNumber);
        return Client.PinCode() == PinCode ? Client : _GetEmptyClientObject();
    }

    static bool IsClientExist(string AccountNumber)
    {
        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        return (!Client1.IsEmpty());
    }

    static bool IsClientExist(string AccountNumber, string PinCode)
    {
        clsBankClient Client1 = clsBankClient::Find(AccountNumber, PinCode);
        return (!Client1.IsEmpty());
    }

    static clsBankClient CreateNewClient(string AccountNumber)
    {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }

    enum enSaveResult
    {
        svNullObject = 0,
        svSuccessful = 1,
        svExistingAccountNumber = 2
    };

    enSaveResult Save()
    {
        switch (_Mode)
        {
            case enMode::EmptyMode:
            {
                return enSaveResult::svNullObject;
            }

            case enMode::UpdateMode:
            {
                _Update();
                return enSaveResult::svSuccessful;
            }
            case enMode::AddNewMode:
            {
                if (IsClientExist(_AccountNumber))
                {
                    return enSaveResult::svExistingAccountNumber;
                }
                else
                {
                    _AddNew();
                    _Mode = enMode::UpdateMode;
                    return enSaveResult::svSuccessful;
                }
            }
        }
        return enSaveResult::svNullObject;
    }

    bool Delete()
    {
        vector<clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();
        for (clsBankClient &Client : _vClients)
        {
            if (Client.AccountNumber() == AccountNumber())
            {
                Client._MarkedForDeleted = true;
                _SaveCleintsDataToFile(_vClients);
                *this = _GetEmptyClientObject();
                return true;
            }
        }
        return false;
    }

    static vector<clsBankClient> GetClientsList()
    {
        return _LoadClientsDataFromFile();
    }

    static double GetTotalBalances()
    {
        vector<clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();
        double TotalBalances = 0;
        for (const clsBankClient &Client : _vClients)
        {
            TotalBalances += Client._AccountBalance;
        }
        return TotalBalances;
    }

    bool Deposit(float Amount) 
    {
        _AccountBalance += Amount;
        enSaveResult SaveResults = Save();
        return SaveResults == enSaveResult::svSuccessful;
    }

    bool Withdraw(float Amount) 
    {
        if(Amount > _AccountBalance || Amount < 0) 
        {
            return false;
        }
        return Deposit(-Amount);
    }

    bool Transfer(float Amount, clsBankClient &DestinationClient)
    {
        if(!this->Withdraw(Amount)) {
            return false;
        }
        return DestinationClient.Deposit(Amount);
    }

    void RegisterTransferLog(float Amount, clsBankClient &DestinationClient, string UserName)
    {
        clsTransferLog ClientTransferLog(_AccountNumber, DestinationClient._AccountNumber, Amount, _AccountBalance, DestinationClient._AccountBalance, UserName);
        ClientTransferLog.Save();
    }
};