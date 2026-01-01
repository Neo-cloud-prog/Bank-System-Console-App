#pragma once
#include <iostream>
#include <ctime>
#include <vector>
#include "clsString.h"

class clsTime
{
private:
    short _Hour = 0;
    short _Minutes = 0;
    short _Seconds = 0;
public:
    clsTime(short Hour, short Minutes, short Seconds)
    {
        _Hour = Hour;
        _Minutes = Minutes;
        _Seconds = Seconds;
    }
    
    clsTime(string StringTime)
    {
        clsTime Time = StringToTime(StringTime);
        _Hour = Time.Hour();
        _Minutes = Time.Minutes();
        _Seconds = Time.Seconds();
    }

    clsTime()
    {
        std::time_t currentTime = std::time(nullptr);
        std::tm* localTime = std::localtime(&currentTime);
        _Hour = localTime->tm_hour;
        _Minutes = localTime->tm_min;
        _Seconds = localTime->tm_sec;
    }

    void Hour(short Hour)
    {
        _Hour = Hour;
    }

    short Hour()
    {
        return _Hour;
    }

    void Minutes(short Minutes)
    {
        _Minutes = Minutes;
    }

    short Minutes()
    {
        return _Minutes;
    }

    void Seconds(short Seconds)
    {
        _Seconds = Seconds;
    }

    short Seconds()
    {
        return _Seconds;
    }

    static clsTime Now()
    {
        return clsTime();
    }

    static clsTime StringToTime(string Time)
    {
        vector<string> vTime = clsString::Split(Time, ":");
        return clsTime(stoi(vTime[0]), stoi(vTime[1]), stoi(vTime[3]));
    }

    static string TimeToString(clsTime Time) 
    {
        string StringTime = "";
        StringTime += to_string(Time.Hour()) + ":";
        StringTime += to_string(Time.Minutes()) + ":";
        StringTime += to_string(Time.Seconds());
        return StringTime;
    }

    string ToString() 
    {
        return TimeToString(*this);
    }
};
