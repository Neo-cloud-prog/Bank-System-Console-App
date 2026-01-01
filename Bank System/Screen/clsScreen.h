#pragma once
#include <iostream>
#include "../Global.h"
#include "../Lib/clsDate.h"
using namespace std;

class clsScreen
{
protected :
    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        cout << "\t\t\t\t\t______________________________________";
        cout << "\n\n\t\t\t\t\t  " << Title;
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;
        }
        cout << "\n\t\t\t\t\t______________________________________\n\n";
        cout << "\t\t\t\t\tUser: " << (Global::User.IsEmpty() ? "Null" : Global::User.UserName());
        cout << "\t\tDate: " << clsDate().ToString() << "\n\n";
    }

    static void _ResetScreen()
    {
        cout << "\033[2J\033[1;1H";
    }

    static void _GoBackTo(void (*BackScreen)()) 
    {
        cout << "\n\nPress any key to go back to main menu...";
        cin.ignore();
        cin.get();
        BackScreen();
    }

    static void _Show(void (*Screen)()) 
    {
        _ResetScreen();
        Screen();
    }

    static void _AccessDeniedMessage() 
    {
        _DrawScreenHeader(" Access Denied! Contact Your Admin");
    }

    static void _GuardedRun(void (*Screen)(), clsUser::enPermissions RequiredPermission) 
    {
        if (!Global::User.AuthorisedTo(RequiredPermission)) {
            _Show(_AccessDeniedMessage);
        } else {
            _Show(Screen); 
        }
    }
};
