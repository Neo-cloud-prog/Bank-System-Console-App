#pragma once
#include <iostream>
#include <iomanip>
#include "../clsScreen.h"
#include "../../Core/clsUser.h"

class clsRegisterLoginScreen : protected clsScreen
{
private:
    static void _PrintRegisterLoginRecordLine(clsUser::clsRegisterLogin RegisterLogin)
    {
        cout << setw(8) << left << "" << "| " << setw(35) << left << RegisterLogin.LoginDateTime();
        cout << "| " << setw(20) << left << RegisterLogin.LogedUserName();
        cout << "| " << setw(20) << left << RegisterLogin.LogedPassword();
        cout << "| " << setw(10) << left << RegisterLogin.LogedPermissions();
    }
public:
    static void ShowRegisterLoginsList()
    {

        vector<clsUser::clsRegisterLogin> vRegisterLogins = clsUser::clsRegisterLogin::List();
        string Title = "\t  Register Login List Screen";
        string SubTitle = "\t    (" + to_string(vRegisterLogins.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

         cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(35) << "Date/Time";
        cout << "| " << left << setw(20) << "UserName";
        cout << "| " << left << setw(20) << "Password";
        cout << "| " << left << setw(10) << "Permissions";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vRegisterLogins.size() == 0)
            cout << "\t\t\t\tNo Logins Available In the System!";
        else 
        {
            for (clsUser::clsRegisterLogin &RegisterLogin : vRegisterLogins)
            {
                _PrintRegisterLoginRecordLine(RegisterLogin);
                cout << endl;
            }
        }
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;
    }
};