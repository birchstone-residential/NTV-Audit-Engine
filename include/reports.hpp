#ifndef __reports__hpp__
#define __reports__hpp__

#include <vector>

#include "datetime.hpp"

struct Score
{
    char letter = 'F';
    int  points = 4;

    void operator ++()
    {
        switch (letter)
        {
            case 'F':
                letter = 'D';
                points = 3;
            break;

            case 'D':
                letter = 'C';
                points = 2;
            break;

            case 'C':
                letter = 'B';
                points = 1;
            break;

            case 'B':
                letter = 'A';
                points = 0;
            break;

            default:
            break;
        }
    }
};

struct NTVAuditEntry
{
    std::string __property_;

    datetime    __date_added_;
    std::string __bldg_unit_;
    std::string __resident_;
    datetime    __notice_given_;
    datetime    __lease_end_date_;
    datetime    __move_out_date_;
    std::string __move_out_reason_;
    bool        __early_termination_;
    datetime    __available_date_;
    int         __notice_date_range_;
    int         __turn_time_date_range_;
    int         __document_uploaded_         = 1;
    int         __matching_dates_            = 1;
    int         __available_date_accurate_   = 1;
    int         __skips_inspection_complete_ = 1;
    std::string __notes_;
    Score       __score_;
};

struct LeaseActivity_NoticesGiven
{
    std::string __property_;

    std::string __bldg_unit_;
    std::string __unit_type_;
    std::string __resident_;
    datetime    __notice_given_;
    datetime    __lease_end_date_;
    datetime    __move_out_date_;
    std::string __move_out_reason_;
    bool        __early_termination_;
};

struct HouseholdDocuments
{
    std::string __property_;

    std::string __bldg_unit_;
    std::string __primary_resident_;
    std::string __document_type_;
    std::string __document_title_;
    std::string __document_name_;
    std::string __document_applies_to_;
    datetime    __date_added_;
    bool        __in_resident_portal_;
};

struct Availability
{
    std::string __property_;

    std::string __bldg_unit_;
    std::string __unit_type_;
    std::string __floorplan_;
    int         __sqft_;
    double      __market_rent_;
    double      __amenity_rent_;
    double      __prior_lease_rent_;
    datetime    __move_out_;
    int         __days_vacant_;
    double      __est_vacancy_cost_;
    datetime    __available_on_;
    std::string __unit_notes_;
    std::string __resident_;
};

#endif // __reports__hpp__