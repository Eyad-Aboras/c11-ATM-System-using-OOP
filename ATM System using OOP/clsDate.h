#pragma once
#pragma warning(disable : 4996)
#include <iostream>
#include <string>
#include "clsString.h"

using namespace std;


class clsDate
{

private  :
    short _Day;
    short _Month;
    short _Year;
  

public :
	clsDate(){
        
        time_t t = time(0);
        tm* now = localtime(&t);

        _Day = now->tm_mday;
        _Month = now->tm_mon + 1;
        _Year = now->tm_year + 1900;
       
    }

	clsDate(short Day , short Month , short Year)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;

	}

    clsDate(string DateString)
    {
        clsDate Date;
        vector <string > vDate = clsString::Split(DateString, "/");

        _Day = stoi(vDate[0]);
        _Month = stoi(vDate[1]);
        _Year = stoi(vDate[2]);

    }

    clsDate(short DateOrderInYear, short Year)
    {
        clsDate Date1 = GetDateFromDayOrderInYear(DateOrderInYear, Year);

        _Day = Date1.Day;
        _Month = Date1.Month;
        _Year = Date1.Year;

    }

    void SetDay(short Day)
    {
        _Day = Day;
    }

    short GetDay()
    {
        return _Day;
    }

    __declspec(property(get = GetDay, put = SetDay)) short Day;

    void SetMonth(short Month)
    {
        _Month = Month;
    }

    short GetMonth()
    {
        return _Month;
    }

    __declspec(property(get = GetMonth, put = SetMonth)) short Month;

    void SetYear(short Year)
    {
        _Year = Year;
    }

    short GetYear()
    {
        return _Year;
    }

    __declspec(property(get = GetYear, put = SetYear)) short Year;

    //void SetHour(short Hour)
    //{
    //    _Hour = Hour;
    //}

    //short GetHour()
    //{
    //    return _Hour;
    //}
    //__declspec(property(get = GetHour, put = SetHour)) short Hour;

    //void SetMinute(short Minute)
    //{
    //    _Minute = Minute;
    //}

    //short GetMinute()
    //{
    //    return _Minute;
    //}
    //__declspec(property(get = GetMinute, put = SetMinute)) short Minute;

    //void SetSecond(short Second)
    //{
    //    _Second = Second;
    //}

    //short GetSecond()
    //{
    //    return _Second;
    //}
    //__declspec(property(get = GetSecond, put = SetSecond)) short Second;



    void Print()
    {
        cout << DateToString() << endl;
    }

    static bool IsLeapYear(short Year)
    {
        // if year divisible by 4 AND not divisible by 100
        //OR if year divisible by 400
        // then it is a leap year 

        return (Year % 100 != 0 && Year % 4 == 0) || (Year % 400 == 0);
    }

    bool IsLeapYear()
    {
        return IsLeapYear(_Year);
    }
    
    static short NumberOfDaysInMonth(short Month, short Year)
    {
        if (Month < 1 || Month > 12)
            return 0;

        int NumberOfDays[12] = { 31, 28,31,30,31,30,31,31,30,31,30,31 };

        return (Month == 2) ? (IsLeapYear(Year) ? 29 : 28) : NumberOfDays[Month - 1];
    }

    short NumberOfDaysInMonth()
    {
        return NumberOfDaysInMonth(Month, Year);
    }

    static short NumberOfDaysInYear(short Year)
    {
        return (IsLeapYear(Year)) ? 366 : 365;

    }

    short NumberOfDaysInYear()
    {
        return NumberOfDaysInYear(Year);
    }

    static short NumberOfHoursInYear(short Year)
    {
        return  NumberOfDaysInYear(Year) * 24;
    }

    short NumberOfHoursInYear()
    {
        return NumberOfHoursInYear(_Year);
    }

    static int NumberOfMinutesInYear(short Year)
    {
        return  NumberOfHoursInYear(Year) * 60;
    }

    int NumberOfMinutesInYear()
    {
        return NumberOfMinutesInYear(_Year);
    }

   static int NumberOfSecondsInYear(short Year)
    {
        return NumberOfMinutesInYear(Year) * 60;
    }

   int NumberOfSecondsInYear()
   {
       return NumberOfSecondsInYear(_Year);
   }

    static short NumberOfHoursInMonth(short Month, short Year)
    {
        return  NumberOfDaysInMonth(Month, Year) * 24;
    }

    short NumberOfHoursInMonth()
    {
        return NumberOfHoursInMonth(_Month , _Year);
    }

    static int NumberOfMinutesInMonth(short Month, short Year)
    {
        return  NumberOfHoursInMonth(Month, Year) * 60;
    }

    int NumberOfMinutesInMonth()
    {
        return NumberOfMinutesInMonth(_Month, _Year);
    }

    static int NumberOfSecondsInMonth(short Month, short Year)
    {
        return NumberOfMinutesInMonth(Month, Year) * 60;
    }

    int NumberOfSecondsInMonth()
    {
        return NumberOfSecondsInMonth(_Month, _Year);
    }

    static string MonthShortName(short MonthYearOrder)
    {
        string arrMonthNames[12] = { "Jan" , "Feb" , "Mar" , "Abr" , "May" , "Jun" , "Jul" ,
            "Aug" , "Sep" , "Oct" , "Nov" , "Dec" };

        return arrMonthNames[MonthYearOrder - 1];
    }

    string MonthShortName()
    {
        return MonthShortName(_Month);
    }

    static bool IsLastDayInAMonth(clsDate Date)
    {
        return (Date.Day == NumberOfDaysInMonth(Date.Month , Date.Year));
    }

    bool IsLastDayInAMonth()
    {
        return IsLastDayInAMonth(*this);
    }

    static bool IsLastMonthInAYear(short Month)
    {
        return (Month == 12);
    }

    bool IsLastMonthInAYear()
    {
        return IsLastMonthInAYear(Month);
    }

    static clsDate AddOneDay(clsDate Date)
    {
        if (IsLastDayInAMonth(Date))
        {
            if (IsLastMonthInAYear(Date.Month))
            {
                Date.Day = 1;
                Date.Month = 1;
                Date.Year++;
            }
            else
            {
                Date.Day = 1;
                Date.Month++;
            }
        }
        else
        {
            Date.Day++;
        }

        return Date;
    }

    void AddOneDay()
    {
        *this = AddOneDay(*this);
    }

    static clsDate AddDays(short Days, clsDate& Date)
    {

        for (int i = 0; i < Days; i++)
        {
            Date = AddOneDay(Date);
       }

        return Date;
    }

    void AddDays(short Days)
    {
        AddDays(Days, *this);
    }

    static clsDate IncreaseDateByOneDay(clsDate &Date)
    {
        if (IsLastDayInAMonth(Date))
        {
            if (IsLastMonthInAYear(Date.Month))
            {
                Date.Day = 1;
                Date.Month = 1;
                Date.Year++;
            }
            else
            {
                Date.Day = 1;
                Date.Month++;
            }
        }
        else
        {
            Date.Day++;
        }

        return Date;
    }

    void IncreaseDateByOneDay()
    {
         IncreaseDateByOneDay(*this);
    }

    static clsDate IncreaseDateByXDays(clsDate &Date, short Days)
    {
        for (int i = 1; i <= Days; i++)
        {
            Date = IncreaseDateByOneDay(Date);
        }
        
        return Date;
    }

    void IncreaseDateByXDays(short Days)
    {
         IncreaseDateByXDays(*this, Days);
    }

    static clsDate IncreaseDateByOneWeek(clsDate &Date)
    {
        for (int i = 1; i <= 7; i++)
        {
            Date = IncreaseDateByOneDay(Date);
        }

        return Date;
    }

    void IncreaseDateByOneWeek()
    {
        IncreaseDateByOneWeek(*this);
    }

    static clsDate  IncreaseDateByXWeeks(clsDate &Date, short Weeks)
    {
        for (int i = 1; i <= Weeks; i++)
        {
            Date = IncreaseDateByOneWeek(Date);
        }
        return Date;
    }

    void IncreaseDateByXWeeks(short Weeks)
    {
         IncreaseDateByXWeeks(*this , Weeks);
    }

    static clsDate IncreaseDateByOneMonth(clsDate &Date)
    {
        if (Date.Month == 12)
        {
            Date.Month = 1;
            Date.Year++;
        }

        else
            Date.Month++;

        // last check day in date should not exceed max days in the current month 
        // example if date is 31/1/2022 increasing one month should not be 31/2/2022 , it should
        // be 28/2/2022

        short NumberOfDaysInCurrentMonth = NumberOfDaysInMonth(Date.Year, Date.Month);
        if (Date.Day > NumberOfDaysInCurrentMonth)
        {
            Date.Day = NumberOfDaysInCurrentMonth;
        }

        return Date;
    }

    void IncreaseDateByOneMonth()
    {
         IncreaseDateByOneMonth(*this);
    }

    static  clsDate IncreaseDateByXMonths(clsDate &Date, short Months)
    {
        for (int i = 1; i <= Months; i++)
        {
            Date = IncreaseDateByOneMonth(Date);
        }
        return Date;
    }

    void IncreaseDateByXMonths(short Months)
    {
        IncreaseDateByXMonths(*this , Months );
    }

    static clsDate IncreaseDateByOneYear(clsDate &Date)
    {
        Date.Year++;
        return Date;
    }

    void IncreaseDateByOneYear()
    {
        IncreaseDateByOneYear(*this);
    }

    static clsDate IncraseDateByXYears(clsDate &Date, short Years)
    {
        Date.Year += Years;
        return Date;
    }

    void IncraseDateByXYears(short Years)
    {
         IncraseDateByXYears(*this, Years);
    }

    static clsDate IncreaseDateByOneDecade(clsDate &Date)
    {
        // Period of 10 Years 
        Date.Year += 10;
        return Date;
    }

    void IncreaseDateByOneDecade()
    {
        IncreaseDateByOneDecade(*this);
    }

    static clsDate IncreaseDateByXDecades(clsDate &Date, short Decades)
    {
        Date.Year += (10 * Decades);
        return Date;
    }

    void IncreaseDateByXDecades(short Decades)
    {
        IncreaseDateByXDecades(*this, Decades);
    }

    static clsDate IncreaseDateByOneCentury(clsDate &Date)
    {
        // period of 100 years 
        Date.Year += 100;
        return Date;
    }

    void IncreaseDateByOneCentury()
    {
         IncreaseDateByOneCentury(*this);
    }

    static clsDate IncreaseDateByOneMillenium(clsDate &Date)
    {
        // period of 1000 years 

        Date.Year += 1000;
        return Date;
    }

    void IncreaseDateByOneMillenium()
    {
         IncreaseDateByOneMillenium(*this);
    }

    static clsDate DecreaseDateByOneDay(clsDate &Date)
    {
        if (Date.Day == 1)
        {
            if (Date.Month == 1)
            {
                Date.Day = 31;
                Date.Month = 12;
                Date.Year--;
            }
            else
            {
                Date.Month--;
                Date.Day = NumberOfDaysInMonth(Date.Month, Date.Year);
            }
        }
        else
        {
            Date.Day--;
        }

        return Date;
    }

    void DecreaseDateByOneDay()
    {
         DecreaseDateByOneDay(*this);
    }

   static clsDate DecreaseDateByXDays(clsDate &Date, short Days)
    {
        for (int i = 1; i <= Days; i++)
        {
            Date = DecreaseDateByOneDay(Date);
        }
        return Date;
    }

   void DecreaseDateByXDays(short Days)
   {
        DecreaseDateByXDays(*this , Days);
   }

    static clsDate DecreaseDateByOneWeek(clsDate &Date)
    {
        for (int i = 1; i <= 7; i++)
        {
            Date = DecreaseDateByOneDay(Date);

        }
        return Date;
    }

    void DecreaseDateByOneWeek()
    {
        DecreaseDateByOneWeek(*this);
    }

    static clsDate DecreaseDateByXWeeks(clsDate &Date, short Weeks)
    {
        for (int i = 1; i <= Weeks; i++)
        {
            Date = DecreaseDateByOneWeek(Date);
        }
        return Date;
    }

    void DecreaseDateByXWeeks(short Weeks)
    {
       DecreaseDateByXWeeks(*this, Weeks);
    }

    static clsDate DecreaseDateByOneMonth(clsDate &Date)
    {
        if (Date.Month == 1)
        {
            Date.Month = 12;
            Date.Year--;
        }
        else
            Date.Month--;

        // last check day in date should not exceed max days in the current month 
           // example if date is 31/3/2022 decreasing one month should not be 31/2/2022 , it should
           // be 28/2/2022
        short NumberOfDaysInAPerviousMonth = NumberOfDaysInMonth(Date.Month, Date.Year);
        if (Date.Day > NumberOfDaysInAPerviousMonth)
        {
            Date.Day = NumberOfDaysInAPerviousMonth;
        }

        return Date;
    }

    void DecreaseDateByOneMonth()
    {
         DecreaseDateByOneMonth(*this);
    }

    static clsDate DecreaseDateByXMonths(clsDate &Date, short Months)
    {
        for (int i = 1; i <= Months; i++)
        {
            Date = DecreaseDateByOneMonth(Date);
        }

        return Date;
    }

    void DecreaseDateByXMonths(short Months)
    {
         DecreaseDateByXMonths(*this, Months);
    }

    static clsDate DecreaseDateByOneYear(clsDate &Date)
    {
        Date.Year--;
        return Date;
    }

    void DecreaseDateByOneYear()
    {
         DecreaseDateByOneYear(*this);
    }

    static clsDate DecreaseDateByXYears(clsDate &Date, short Years)
    {
        Date.Year -= Years;
        return Date;
    }

    void DecreaseDateByXYears(short Years)
    {
        DecreaseDateByXYears(*this, Years);
    }

    static clsDate DecreaseDateByOneDecade(clsDate &Date)
    {
        // Decade = 10 Years 
        Date.Year -= 10;
        return Date;
    }

    void DecreaseDateByOneDecade()
    {
         DecreaseDateByOneDecade(*this);
    }

   static  clsDate DecreaseDateByXDecades(clsDate &Date, short Decades)
    {
        Date.Year -= 10 * Decades;

        return Date;
    }

   void DecreaseDateByXDecades(short Decades)
   {
        DecreaseDateByXDecades(*this, Decades);
   }

   static clsDate DecreaseDateByOneCentury(clsDate &Date)
    {
        // One Century = 100 Year 
        Date.Year -= 100;
        return Date;
    }

   void DecreaseDateByOneCentury()
   {
       DecreaseDateByOneCentury(*this);
   }

   static clsDate DecreaseDateByOneMillennium(clsDate &Date)
    {
        // Millennium = 1000 Year 
        Date.Year -= 1000;
        return Date;

    }

   void DecreaseDateByOneMillennium()
   {
        DecreaseDateByOneMillennium(*this);
   }

    static string DayShortName(short DayOfWeekOrder)
    {
        string arrDayNames[7] = { "Sun", "Mon" , "Tue" , "Wed" , "Thur" , "Fri" , "Sat" };

        return arrDayNames[DayOfWeekOrder];
    }
 
    static string DayShortName(short Day, short Month, short Year)
    {
        string arrDayNames[7] = { "Sun", "Mon" , "Tue" , "Wed" , "Thur" , "Fri" , "Sat" };

        return arrDayNames[DayOfWeekOrder(Day , Month , Year)];
    }

    string DayShortName()
    {
        string arrDayNames[7] = { "Sun", "Mon" , "Tue" , "Wed" , "Thur" , "Fri" , "Sat" };

        return arrDayNames[DayOfWeekOrder(_Day , _Month , _Year)];
    }

    static bool IsDate1BeforDate2(clsDate Date1, clsDate Date2)
    {
        return ((Date1.Year < Date2.Year) ? true : (Date1.Year == Date2.Year) ? (Date1.Month < Date2.Month) ? true : (Date1.Month == Date2.Month) ? (Date1.Day < Date2.Day) : false : false);
    }
    
    bool IsDateBeforDate2(clsDate Date2)
    {
        return IsDate1BeforDate2(*this, Date2);
    }

    static clsDate   GetSystemDate()
    {
        
        short Day, Month, Year;
        time_t t = time(0);
        tm* now = localtime(&t);

        Day = now->tm_mday;
        Month = now->tm_mon + 1;
        Year = now->tm_year + 1900;

        return clsDate(Day , Month , Year);

    }

    static short DayOfWeekOrder(short Day, short Month, short  Year)
    {
        short a, y, m;

        a = (14 - Month) / 12;
        y = Year - a;
        m = Month + (12 * a) - 2;

        return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;


    }

    static short DayOfWeekOrder(clsDate Date)
    {
        return DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
    }

    short DayOfWeekOrder()
    {
        return DayOfWeekOrder(*this);
    }

    static bool IsEndOfWeek(clsDate Date)
    {
        return (DayOfWeekOrder(Date) == 6);
    }

    bool IsEndOfWeek()
    {
        return IsEndOfWeek(*this);
    }

    static void SwapDates(clsDate& Date1, clsDate& Date2)
    {
        clsDate SwapDate;

        SwapDate = Date1;
        Date1 = Date2;
        Date2 = SwapDate;

    }

    void SwapDates(clsDate& Date2)
    {
        SwapDates(*this, Date2);
    }

    static int GetDifferenceInDays(clsDate Date1, clsDate Date2, bool IncludeEndDay = false)
    {
        int Days = 0;
        short SwapFlagValue = 1;

        if (!IsDate1BeforDate2(Date1, Date2))
        {
            SwapDates(Date1, Date2);
            SwapFlagValue = -1;
        }

        while (IsDate1BeforDate2(Date1, Date2))
        {
            Days += 1;
            Date1 = IncreaseDateByOneDay(Date1);

        }

        return IncludeEndDay ? ++Days * SwapFlagValue : Days * SwapFlagValue;
    }

    int GetDifferenceInDays(clsDate Date2, bool IncludeEndDay = false)
    {
        return  GetDifferenceInDays(*this, Date2, IncludeEndDay);
    }
    
    static bool IsWeekEnd(clsDate Date)
    {
        // Weekends are Thur(4) and Fri(5) in Yemen
        short DayIndex = DayOfWeekOrder(Date);
        return (DayIndex == 4 || DayIndex == 5);

    }

    bool IsWeekEnd()
    {
        return IsWeekEnd(*this);
    }

    static bool IsBusinessDay(clsDate Date)
    {
        return (!IsWeekEnd(Date));
    }

    bool IsBusinessDay()
    {
        return IsBusinessDay(*this);
    }

    static short DaysUntilTheEndOfWeek(clsDate Date)
    {
        return (6 - DayOfWeekOrder(Date));
    }

    short DaysUntilTheEndOfWeek()
    {
        return DaysUntilTheEndOfWeek(*this);
    }

    static short DaysUntilTheEndOfMonth(clsDate Date)
    {
        clsDate EndOfMonthDate;
        EndOfMonthDate.Day = NumberOfDaysInMonth(Date.Month, Date.Year);
        EndOfMonthDate.Month = Date.Month;
        EndOfMonthDate.Year = Date.Year;

        return GetDifferenceInDays(Date, EndOfMonthDate, true);

    }

    short DaysUntilTheEndOfMonth()
    {
        return DaysUntilTheEndOfMonth(*this);
    }

    static short DaysUntilTheEndOfYear(clsDate Date)
    {
        clsDate EndOfYearDate;
        EndOfYearDate.Day = 31;
        EndOfYearDate.Month = 12;
        EndOfYearDate.Year = Date.Year;

        return GetDifferenceInDays(Date, EndOfYearDate, true);
    }

    short DaysUntilTheEndOfYear()
    {
        return DaysUntilTheEndOfYear(*this);
    }

    static short CalculateMyAgeInDays(clsDate DateOfBirth)
    {
        return GetDifferenceInDays(DateOfBirth, clsDate::GetSystemDate(), true);
    }

    static short CalculateBusinessDays(clsDate DateFrom, clsDate DateTo)
    {
        short DaysCount = 0;

        while (IsDate1BeforDate2(DateFrom, DateTo))
        {
            if (IsBusinessDay(DateFrom))
                DaysCount++;

            DateFrom = IncreaseDateByOneDay(DateFrom);
        }

        return DaysCount;
    }

    short CalculateBusinessDays(clsDate Date2)
    {
        return CalculateBusinessDays(*this, Date2);
    }

    static short CalculatVacationDays(clsDate DateFrom, clsDate DateTo)
    {
     
        return CalculateBusinessDays(DateFrom, DateTo);
    }

    short CalculatVacationDays(clsDate DateTo)
    {
        return CalculatVacationDays(*this, DateTo);
    }

    static clsDate CalculateVacationReturnDate(clsDate DateFrom, short VacationDays)
    {
        short WeekEndCounter = 0;

        // in case the date is weekend keep adding one day until you reach business day
        // we get rid of all weekends befor the first businedd day 
        while (IsWeekEnd(DateFrom))
        {
            DateFrom = IncreaseDateByOneDay(DateFrom);
        }


        // here we increase the vacation dates to add all weekends to it .
        for (int i = 1; i <= VacationDays + WeekEndCounter; i++)
        {
            if (IsWeekEnd(DateFrom))
                WeekEndCounter++;

            DateFrom = IncreaseDateByOneDay(DateFrom);
        }

        // in case the return date is week end keep adding one day until you reach business day .
        while (IsWeekEnd(DateFrom))
        {
            DateFrom = IncreaseDateByOneDay(DateFrom);
        }
        return DateFrom;
    }
    
    clsDate CalculateVacationReturnDate(short VacationDays)
    {
        return CalculateVacationReturnDate(*this, VacationDays);
    }

    static bool IsDate1EqualDate2(clsDate Date1, clsDate Date2)
    {
        return (Date1.Year == Date2.Year) ? ((Date1.Month == Date2.Month) ? ((Date1.Day == Date2.Day) ? true : false) : false) : false;
    }

    bool IsDateEqualDate2(clsDate Date2)
    {
        return IsDate1EqualDate2(*this, Date2);
    }

   static  bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
    {
        return (!IsDate1BeforDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
    }

   bool IsDateAfterDate2(clsDate Date2)
   {
       return IsDate1AfterDate2(*this, Date2);
   }

    enum enDateCompare { Befor = -1, Equal = 0, After = 1 };

    static enDateCompare CompareDates(clsDate Date1, clsDate Date2)
    {
        if (IsDate1BeforDate2(Date1, Date2))
            return enDateCompare::Befor;

        if (IsDate1EqualDate2(Date1, Date2))
            return enDateCompare::Equal;

        /* else if (IsDate1AfterDate2(Date1 , Date2))
             return enCompareDate::After;*/

             //  this is faster 
        return enDateCompare::After;

    }

    enDateCompare CompareDates(clsDate Date2)
    {
        return CompareDates(*this, Date2);
    }

    static bool IsValidDate(clsDate Date)
    {
        if (Date.Day < 1 || Date.Day > 31)
            return false;

        if (Date.Month < 1 || Date.Month > 12)
            return false;

        if (Date.Month == 2)
        {
            if (IsLeapYear(Date.Year))
            {
                if (Date.Day > 29)
                    return false;
            }
            else
            {
                if (Date.Day > 28)
                    return false;
            }
        }
    
        short DaysInMonth = NumberOfDaysInMonth(Date.Month, Date.Year);

        if (Date.Day > DaysInMonth)
            return false;

        return true;
    }

    bool IsValid()
    {
        return IsValidDate(*this);
    }

    static clsDate StringToDate(string DateString)
    {
        clsDate Date;
        vector <string > vDate = clsString::Split(DateString, "/");

        Date.Day = stoi(vDate[0]);
        Date.Month = stoi(vDate[1]);
        Date.Year = stoi(vDate[2]);

        return Date;
    }

    static string DateToString(clsDate Date)
    {
        return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year) 
            ;
    }

    string DateToString()
    {
        return DateToString(*this);
    }

    static string GetSystemDateTimeString()
    {
        time_t t = time(0);
        tm* now = localtime(&t);

        short Day, Month, Year, Hour, Minute, Second;
        Day = now->tm_mday;
        Month = now->tm_mon + 1;
        Year = now->tm_year + 1900;
        Hour = now->tm_hour;
        Minute = now->tm_min;
        Second = now->tm_sec;

        return to_string(Day) + "/" + to_string(Month) + "/" + to_string(Year)
            + " - "
            + to_string(Hour) + ":" +
            to_string(Minute) + ":" +
            to_string(Second);

   }

   static void PrintMonthCalendar(short Month, short Year)
    {
        // Index of the day from 0 to 6 
        int Current = DayOfWeekOrder(1, Month, Year);

        short NumberOfDaysInAMonth = NumberOfDaysInMonth(Month, Year);

        // print the current month name 
        printf("\n__________________%s________________\n\n",
            MonthShortName(Month).c_str());

        // print the colums 
        printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat \n");

        // print appropiate spaces 
        int i;
        for (i = 0; i < Current; i++)
            printf("     ");


        for (int j = 1; j <= NumberOfDaysInAMonth; j++)
        {
            printf("%5d", j);

            if (++i == 7)
            {
                i = 0;
                printf("\n");
            }
        }

        printf("\n____________________________________\n");
    }

   void PrintMonthCalendar()
   {
       PrintMonthCalendar(_Month, _Year);
   }

   static void PrintYearCalendar(short Year)
    {
        printf("\n_____________________________________\n");
        printf("\n             Calender - %d\n", Year);
        printf("_____________________________________\n\n");

        for (int i = 1; i <= 12; i++)
        {
            PrintMonthCalendar(i, Year);
        }
    }

   void PrintYearCalendar()
   {
       PrintYearCalendar(_Year);
   }

   static short NumberOfDaysFromTheBeginingOfTheYear(short Day, short Month, short Year)
    {
        short TotalDays = 0;

        for (int i = 1; i <= Month - 1; i++)
        {
            TotalDays += NumberOfDaysInMonth(i, Year);
        }

        TotalDays += Day;

        return TotalDays;
    }

   short NumberOfDaysFromTheBeginingOfTheYear()
   {
       return NumberOfDaysFromTheBeginingOfTheYear(_Day, _Month, _Year);
   }
   
    static clsDate GetDateFromDayOrderInYear(short DayOrderInYear, short Year)
    {
        clsDate Date;
        short RemainingDays = DayOrderInYear;
        short MonthDays;

        Date.Year = Year;
        Date.Month = 1;

        while (true)
        {
            MonthDays = NumberOfDaysInMonth(Date.Month, Year);

            if (RemainingDays > MonthDays)
            {
                RemainingDays -= MonthDays;
                Date.Month++;
            }

            else
            {
                Date.Day = RemainingDays;
                break;
            }

        }

            return Date;
        }

    
 };

