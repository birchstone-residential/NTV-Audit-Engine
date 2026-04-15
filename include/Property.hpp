#ifndef __Property__hpp__
#define __Property__hpp__

#include "reports.hpp"

struct Property {
    Property() = default;
    ~Property() = default;

    std::string __name_;
    std::string __entrata_name_;
    unsigned    __id_;

    std::vector<LeaseActivity_NoticesGiven>  __lease_activity_;
    std::vector<HouseholdDocuments>          __household_documents_;
    std::vector<Availability>                __availability_;

    std::vector<NTVAuditEntry>               __ntv_audit_entries_;
};

#endif // __Property__hpp__