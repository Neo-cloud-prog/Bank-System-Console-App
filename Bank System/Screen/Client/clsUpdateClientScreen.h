#pragma once
#include <iostream>
#include "../clsScreen.h"
#include "../../Core/clsBankClient.h"
#include "../../Lib/clsInputValidate.h"

class clsUpdateClientScreen : protected clsScreen
{
private:
    static void _ReadClientInfo(clsBankClient &Client)
    {
        cout << "\nEnter FirstName: ";
        Client.FirstName(clsInputValidate::ReadString());

        cout << "\nEnter LastName: ";
        Client.LastName(clsInputValidate::ReadString());

        cout << "\nEnter Email: ";
        Client.Email(clsInputValidate::ReadString());

        cout << "\nEnter Phone: ";
        Client.Phone(clsInputValidate::ReadString());

        cout << "\nEnter PinCode: ";
        Client.PinCode(clsInputValidate::ReadString());

        cout << "\nEnter Account Balance: ";
        Client.AccountBalance(clsInputValidate::ReadNumber<float>());
    }

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName();
        cout << "\nLastName    : " << Client.LastName();
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email();
        cout << "\nPhone       : " << Client.Phone();
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode();
        cout << "\nBalance     : " << Client.AccountBalance();
        cout << "\n___________________\n";
    }

    static string _ReadAccountNumber()
    {
        cout << "\nPlease enter AccountNumber? ";
        string AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        return AccountNumber;
    }
public:
    static void ShowUpdateClientScreen()
    {
        _DrawScreenHeader("\tUpdate Client Screen");

        string AccountNumber = _ReadAccountNumber();

        clsBankClient Client = clsBankClient::Find(AccountNumber);

        _PrintClient(Client);

        cout << "\nAre you sure you want to update this client y/n? ";

        if (clsInputValidate::ReadYesNo())
        {

            cout << "\n\nUpdate Client Info:";
            cout << "\n____________________\n";

            _ReadClientInfo(Client);

            clsBankClient::enSaveResult SaveResult;

            SaveResult = Client.Save();

            switch (SaveResult)
            {
                case clsBankClient::enSaveResult::svSuccessful:
                {
                    cout << "\nAccount Updated Successfully :-)\n";
                    _PrintClient(Client);
                    break;
                }
                case clsBankClient::enSaveResult::svNullObject:
                {
                    cout << "\nError account was not saved because it's Empty";
                    break;
                }
            }
        }
    }
};
