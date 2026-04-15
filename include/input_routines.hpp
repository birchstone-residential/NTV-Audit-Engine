#ifndef __input_routines__hpp__
#define __input_routines__hpp__

#include "PropertyList.hpp"
#include "helper_functions.hpp"
#include "rapidcsv.h"
#include "dictionaries.hpp"

void populateNTVAuditEntries(PropertyList& propList)
{
    // Create a vector of structs to store the results
    std::vector<NTVAuditEntry> vect;

    for (auto &prop: propList())
    {
        for (auto &item: prop.__lease_activity_)
        {
            NTVAuditEntry data;

            data.__property_             = item.__property_;
            data.__bldg_unit_            = item.__bldg_unit_;
            data.__resident_             = item.__resident_;
            data.__notice_given_         = item.__notice_given_;
            data.__lease_end_date_       = item.__lease_end_date_;
            data.__move_out_date_        = item.__move_out_date_;
            data.__move_out_reason_      = item.__move_out_reason_;
            data.__early_termination_    = item.__early_termination_;
            data.__notice_date_range_    = daysBetween(data.__notice_given_.asString_YYYYMMDD(), 
                                                       data.__move_out_date_.asString_YYYYMMDD());

            vect.push_back(data);
        }
    }

    ///< SET: Available Date
    ///< SET: Turn Time Date Range
    ///< SET: Available Date Accurate
    for (auto &prop: propList())
    {
        for (auto& item: prop.__availability_)
        {
            for (auto &entry: vect)
            {
                if (item.__bldg_unit_ == entry.__bldg_unit_)
                {
                    entry.__available_date_ = item.__available_on_;
                    entry.__turn_time_date_range_ = daysBetween(entry.__move_out_date_.asString_YYYYMMDD(),
                                                                entry.__available_date_.asString_YYYYMMDD());

                    if (entry.__turn_time_date_range_ >= 7)
                        entry.__available_date_accurate_ = 0;
                }
            }
        }
    }

    ///< SET: Document Uploaded
    ///< SET: Date Added
    for (auto &prop: propList())
    {
        for (auto &item: prop.__household_documents_)
        {
            for (auto &entry: vect)
            {
                if (item.__bldg_unit_ == entry.__bldg_unit_  &&  item.__document_type_ == "Notice to Vacate")
                {
                    std::cout << "Found NTV for unit " << item.__bldg_unit_ << std::endl;
                    entry.__document_uploaded_ = 0;
                    entry.__date_added_ = item.__date_added_;
                }
            }
        }
    }

    // Inject the vector into the PropertyList by matching the property name
    for (auto &item: vect)
        for (auto &prop: propList())
            if (item.__property_ == prop.__entrata_name_)
                prop.__ntv_audit_entries_.push_back(item);
}

void inputLeaseActivity_NoticesGiven(PropertyList& propList)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/clean/Lease Activity.csv";

    // Load the CSV file into a rapidcsv::Document
    rapidcsv::Document doc(FILENAME);

    // Get the number of rows (excluding the header)
    int numRows = doc.GetRowCount();

    // Create a vector of structs to store the results
    std::vector<LeaseActivity_NoticesGiven> vect;

    // Loop through each row and extract the data
    for (int i = 0; i < numRows; i++)
    {
        LeaseActivity_NoticesGiven data;

        data.__property_                 = doc.GetCell<std::string>("Property", i);
        
        data.__bldg_unit_                = doc.GetCell<std::string>("Bldg-Unit", i);
        data.__unit_type_                = doc.GetCell<std::string>("Unit Type", i);
        data.__resident_                 = doc.GetCell<std::string>("Resident", i);
        data.__notice_given_             = datetime(doc.GetCell<std::string>("Notice Given", i));
        data.__lease_end_date_           = datetime(doc.GetCell<std::string>("Lease End Date", i));
        data.__move_out_date_            = datetime(doc.GetCell<std::string>("Move-Out Date", i));
        data.__move_out_reason_          = doc.GetCell<std::string>("Move-Out Reason", i);
        data.__early_termination_        = (doc.GetCell<std::string>("Early Termination", i) == "Yes") ? true : false;

        vect.push_back(data);
    }

    // Inject the vector into the PropertyList by matching the property name
    for (auto &item: vect)
        for (auto &prop: propList())
            if (item.__property_ == prop.__entrata_name_)
                prop.__lease_activity_.push_back(item);

    // Print the number of "items" (rows of data) processed
    PRINT_NUM_ITEMS_PROCESSED(vect.size());

    sNumRowsProcessed += vect.size();

    PRINT_FUNCTION_STOP();
}

void inputHouseholdDocuments(PropertyList& propList)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/clean/Household Documents.csv";

    // Load the CSV file into a rapidcsv::Document
    rapidcsv::Document doc(FILENAME);

    // Get the number of rows (excluding the header)
    int numRows = doc.GetRowCount();

    // Create a vector of structs to store the results
    std::vector<HouseholdDocuments> vect;

    // Loop through each row and extract the data
    for (int i = 0; i < numRows; i++)
    {
        HouseholdDocuments data;

        data.__property_                 = doc.GetCell<std::string>("Property", i);
        
        data.__bldg_unit_                = doc.GetCell<std::string>("Bldg-Unit", i);
        data.__primary_resident_         = doc.GetCell<std::string>("Primary Resident", i);
        data.__document_type_            = doc.GetCell<std::string>("Document Type", i);
        data.__document_title_           = doc.GetCell<std::string>("Document Title", i);
        data.__document_name_            = doc.GetCell<std::string>("Document Name", i);
        data.__document_applies_to_      = doc.GetCell<std::string>("Document Applies To", i);
        data.__date_added_               = datetime(doc.GetCell<std::string>("Date Added", i));
        data.__in_resident_portal_       = (doc.GetCell<std::string>("In Resident Portal?", i) == "Yes") ? true : false;

        vect.push_back(data);
    }

    // Inject the vector into the PropertyList by matching the property name
    for (auto &item: vect)
        for (auto &prop: propList())
            if (item.__property_ == prop.__entrata_name_)
                prop.__household_documents_.push_back(item);

    // Print the number of "items" (rows of data) processed
    PRINT_NUM_ITEMS_PROCESSED(vect.size());

    sNumRowsProcessed += vect.size();

    PRINT_FUNCTION_STOP();
}

void inputAvailability(PropertyList& propList)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/clean/Availability_clean.csv";

    // Load the CSV file into a rapidcsv::Document
    rapidcsv::Document doc(FILENAME);

    // Get the number of rows (excluding the header)
    int numRows = doc.GetRowCount();

    // Create a vector of structs to store the results
    std::vector<Availability> vect;

    // Loop through each row and extract the data
    for (int i = 0; i < numRows; i++)
    {
        Availability data;

        data.__property_                 = doc.GetCell<std::string>("Property", i);
        
        data.__bldg_unit_                = doc.GetCell<std::string>("Bldg-Unit", i);
        data.__unit_type_                = doc.GetCell<std::string>("Unit Type", i);
        data.__floorplan_                = doc.GetCell<std::string>("Floor Plan", i);
        data.__sqft_                     = doc.GetCell<int>("SQFT", i);
        data.__market_rent_              = parseDoubleWithCommaAndParentheses(doc.GetCell<std::string>("Market Rent", i));
        data.__amenity_rent_             = parseDoubleWithCommaAndParentheses(doc.GetCell<std::string>("Amenity Rent", i));
        data.__prior_lease_rent_         = parseDoubleWithCommaAndParentheses(doc.GetCell<std::string>("Prior Lease Rent", i));
        data.__move_out_                 = datetime(doc.GetCell<std::string>("Move-Out", i));
        data.__days_vacant_              = doc.GetCell<int>("Days Vacant", i);
        data.__est_vacancy_cost_         = parseDoubleWithCommaAndParentheses(doc.GetCell<std::string>("Est. Vacancy Cost", i));
        data.__available_on_             = datetime(doc.GetCell<std::string>("Available On", i));
        data.__unit_notes_               = doc.GetCell<std::string>("Unit Notes", i);

        vect.push_back(data);
    }

    // Inject the vector into the PropertyList by matching the property name
    for (auto &item: vect)
        for (auto &prop: propList())
            if (item.__property_ == prop.__entrata_name_)
                prop.__availability_.push_back(item);

    // Print the number of "items" (rows of data) processed
    PRINT_NUM_ITEMS_PROCESSED(vect.size());

    sNumRowsProcessed += vect.size();

    PRINT_FUNCTION_STOP();
}

#endif // __input_routines__hpp__