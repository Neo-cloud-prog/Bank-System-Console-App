#pragma once
#include <iostream>
#include <string>
#include "../Screen/ICommunication.h"
using namespace std;

class clsPerson : public ICommunication
{
private:
    string _FirstName;
    string _LastName;
    string _Email;
    string _Phone;
public:
    clsPerson( string FirstName, string LastName, string Email, string Phone)
    {
        _FirstName = FirstName;
        _LastName = LastName;
        _Email = Email;
        _Phone = Phone;
    }

    //Property Set
    void FirstName(string FirstName)
    {
        _FirstName = FirstName;
    }

    //Property Get
    string FirstName()
    {
        return _FirstName;
    }

    //Property Set
    void LastName(string LastName)
    {
        _LastName = LastName;
    }

    //Property Get
    string LastName()
    {
        return _LastName;
    }

    //Property Set
    void Email(string Email)
    {
        _Email = Email;
    }

    //Property Get
    string Email()
    {
        return _Email;
    }

    //Property Set
    void Phone(string Phone)
    {
        _Phone = Phone;
    }

    //Property Get
    string Phone()
    {
        return _Phone;
    }

    string FullName()
    {
        return _FirstName + " " + _LastName;
    }

    void SendEmail(string Title, string Body)
    {
        cout << Title;
        cout << Body;
    }

    void SendFax(string Title, string Body)
    {
        cout << Title;
        cout << Body;
    }
    
    void SendSMS(string Title, string Body)
    {
        cout << Title;
        cout << Body;
    }
};