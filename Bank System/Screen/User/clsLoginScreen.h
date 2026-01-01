#pragma once
#include <iostream>
#include "../clsScreen.h"
#include "../clsMainScreen.h"
#include "../../Core/clsUser.h"
#include "../../Global.h"
#include "../../Lib/clsInputValidate.h"

class clsLoginScreen : protected clsScreen
{
private:
    static string _ReadUserName()
    {
        cout << "Enter Username? ";
        return clsInputValidate::ReadString();
    }

    static string _ReadPassword()
    {
        cout << "Enter Password? ";
        return clsInputValidate::ReadString();
    }

    static bool _Login()
    {
        bool LoginFailed = false;
        short LoginAttempts = 0;
        string UserName = "";
        string Password = "";
        do
        {
            if(LoginFailed) {
                LoginAttempts++;
                cout << "\nInvlaid Username/Password!";
                cout << "\nYou have " << (3 - LoginAttempts) << " remaining login attempts\n\n";
            }
            if(LoginAttempts == 3) {
                cout << "You are locked after 3 failed attempts\n\n";
                return false;
            }
            UserName = _ReadUserName();
            Password = _ReadPassword();
            Global::User = clsUser::Find(UserName, Password);
            LoginFailed = Global::User.IsEmpty();
        } while(LoginFailed);
        Global::User.Log();
        clsMainScreen::MainMenue();
        return true;
    }
public:
    static bool ShowLoginScreen() 
    {
        _ResetScreen();
        _DrawScreenHeader("\t      Login Screen");
        return _Login();
    }
};