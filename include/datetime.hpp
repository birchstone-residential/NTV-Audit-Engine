#ifndef __date_hpp
#define __date_hpp

#include <iostream>
#include <stdexcept>
#include <ctime>
#include <regex>

class datetime
{
    private:

        short unsigned m_month;
        short unsigned m_day;
        short unsigned m_year;
        short unsigned m_hour;
        short unsigned m_minute;
        short unsigned m_second;

    public:

        datetime()
            : m_month(1), m_day(1), m_year(1970), 
              m_hour(0), m_minute(0), m_second(0)
            {}

        datetime(short unsigned month, short unsigned day, short unsigned year,
                 short unsigned hour = 0, short unsigned minute = 0, short unsigned second = 0)
            : m_month(month), m_day(day), m_year(year),
              m_hour(hour), m_minute(minute), m_second(second) {}

        datetime(std::tm tm)
        {
            m_month = tm.tm_mon + 1;
            m_day = tm.tm_mday;
            m_year = tm.tm_year + 1900;
            m_hour = tm.tm_hour;
            m_minute = tm.tm_min;
            m_second = tm.tm_sec;
        }

        datetime(const std::string& dateStr) 
        {
            if (dateStr.size() == 0)
            {
                std::cout << "Failed to create datetime obj from empty string." << std::endl;
                return;
            }

            std::regex pattern_mmddyyyy(R"((\d{2})\D(\d{2})\D(\d{4}))");
            std::regex pattern_yyyymmdd(R"((\d{4})\D(\d{2})\D(\d{2}))");
            std::smatch match;
    
            if (std::regex_match(dateStr, match, pattern_mmddyyyy)) {
                m_month = static_cast<short unsigned>(std::stoi(match[1]));
                m_day   = static_cast<short unsigned>(std::stoi(match[2]));
                m_year  = static_cast<short unsigned>(std::stoi(match[3]));
            } else if (std::regex_match(dateStr, match, pattern_yyyymmdd)) {
                m_year  = static_cast<short unsigned>(std::stoi(match[1]));
                m_month = static_cast<short unsigned>(std::stoi(match[2]));
                m_day   = static_cast<short unsigned>(std::stoi(match[3]));
            } else {
                throw std::invalid_argument("Invalid date format. Use MM/DD/YYYY or YYYY/MM/DD.");
            }
    
            // Optional: Add basic validation
            if (m_month < 1 || m_month > 12 || m_day < 1 || m_day > 31) {
                throw std::out_of_range("Invalid date values.");
            }
        }

        explicit operator bool()
        {
            return asString_MMDDYYYY() != "01/01/1970";
        }

        datetime& operator =(std::string& str) = delete;
        const datetime& operator =(const std::string& str) = delete;

        ~datetime() = default;

        std::string asString_MMDDYYYY(char delimeter = '/')
        {
            std::string result;
            result += (m_month < 10 ? "0" : "") + std::to_string(m_month) + delimeter;
            result += (m_day < 10 ? "0" : "") + std::to_string(m_day) + delimeter;
            result += std::to_string(m_year);
            return result;
        }

        std::string asString_MMDDYYYY_withTime(char delimeter = '/')
        {
            std::string result;
            result += asString_MMDDYYYY() + " ";
            result += (m_hour < 10 ? "0" : "") + std::to_string(m_hour) + ":";
            result += (m_minute < 10 ? "0" : "") + std::to_string(m_minute) + ":";
            result += (m_second < 10 ? "0" : "") + std::to_string(m_second);
            return result;
        }

        std::string asString_YYYYMMDD(char delimeter = '/')
        {
            std::string result;
            result += std::to_string(m_year) + delimeter;
            result += (m_month < 10 ? "0" : "") + std::to_string(m_month) + delimeter;
            result += (m_day < 10 ? "0" : "") + std::to_string(m_day);
            return result;
        }

        std::string asString_YYYYMMDD_withTime(char delimeter = '/')
        {
            std::string result;
            result += asString_YYYYMMDD() + " ";
            result += (m_hour < 10 ? "0" : "") + std::to_string(m_hour) + ":";
            result += (m_minute < 10 ? "0" : "") + std::to_string(m_minute) + ":";
            result += (m_second < 10 ? "0" : "") + std::to_string(m_second);
            return result;
        }

        bool isEmpty()
        {
            return m_month == 1 && 
                   m_day   == 1 && 
                   m_year  == 1970;
        }

        static bool isLeapYear(unsigned y)
        {
            return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        }

        static unsigned daysInMonth(unsigned y, unsigned m)
        {
            switch (m)
            {
                case 1:  return 31;
                case 2:  return isLeapYear(y) ? 29u : 28u;
                case 3:  return 31;
                case 4:  return 30;
                case 5:  return 31;
                case 6:  return 30;
                case 7:  return 31;
                case 8:  return 31;
                case 9:  return 30;
                case 10: return 31;
                case 11: return 30;
                case 12: return 31;
                default: throw std::out_of_range("Invalid month");
            }
        }

        void subtractDays(unsigned days)
        {
            while (days > 0)
            {
                if (days < m_day)
                {
                    // stay in same month
                    m_day = static_cast<short unsigned>(m_day - days);
                    return;
                }

                // jump to previous month
                days -= m_day;

                if (m_month == 1)
                {
                    m_month = 12;
                    if (m_year == 0)
                        throw std::out_of_range("subtractDays would underflow year");
                    --m_year;
                }
                else
                {
                    --m_month;
                }

                m_day = static_cast<short unsigned>(daysInMonth(m_year, m_month));
            }
        }

        int dayOfWeek() const
        {
            int y = m_year;
            int m = m_month;
            int d = m_day;

            // January and February are treated as months 13 and 14 of previous year
            if (m < 3)
            {
                m += 12;
                --y;
            }

            int K = y % 100;      // year of the century
            int J = y / 100;      // zero-based century

            // Zeller’s Congruence (Gregorian)
            int h = (d + (13 * (m + 1)) / 5 + K + (K / 4) + (J / 4) + (5 * J)) % 7;

            // Zeller's output:
            // 0 = Saturday, 1 = Sunday, 2 = Monday, ..., 6 = Friday
            // Convert to: 0 = Sunday, 1 = Monday, ..., 6 = Saturday
            return (h + 6) % 7;
        }

        // Example use:
        // datetime dt("02/06/2026");
        // std::cout << datetime::dayName(dt.dayOfWeek()) << std::endl;
        // output: Friday
        static const char* dayName(int dow)
        {
            static const char* names[] = {
                "Sunday", "Monday", "Tuesday", "Wednesday",
                "Thursday", "Friday", "Saturday"
            };
            return names[dow % 7];
        }
        
        friend std::ostream& operator << (std::ostream& os, const datetime& obj)
        {
            os << (obj.m_month < 10 ? "0" : "") << obj.m_month << "/"
               << (obj.m_day < 10 ? "0" : "") << obj.m_day << "/"
               << obj.m_year << " "
               << (obj.m_hour < 10 ? "0" : "") << obj.m_hour << ":"
               << (obj.m_minute < 10 ? "0" : "") << obj.m_minute << ":"
               << (obj.m_second < 10 ? "0" : "") << obj.m_second;
            return os;
        }
};

#endif // __date_hpp