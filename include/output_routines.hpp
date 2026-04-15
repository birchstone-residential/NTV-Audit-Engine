#ifndef __output_routines__hpp__
#define __output_routines__hpp__

#include "PropertyList.hpp"
#include "dictionaries.hpp"

// Utility to create output directory
void createOutputDirectory()
{
    std::string path = "data/" + sExportDate + "/bin/";
    std::cout << "~ Creating directory: \t\t (" << path << ")" << std::endl;
    fs::create_directories(path);
}

void writeNTVAudit(PropertyList& propList)
{
    static const std::string FILENAME = "data/" + sExportDate + "/bin/NTV Audit.csv";

    std::ofstream outFS(FILENAME, std::ios::out);

    static const std::string path = "data/" + sExportDate + "/_history/Historical.csv";
    int row = countRowsWithData(path);
    //std::cout << "counted " << row << " rows in " << path << std::endl;

    // Write header
    outFS << "Property," 
          << "Date NTV Entered In Entrata,"
          << "Bldg-Unit,"
          << "Resident,"
          << "Notice Variance,"
          << "Notice Entered In Entrata,"
          << "NTV Date Per NTV,"
          << "Lease End Date,"
          << "Move-Out Date Entered In Entrata,"
          << "Move-Out Per NTV,"
          << "Move-Out Reason,"
          << "Early Termination,"
          << "Available Date,"
          << "Available Date Flag,"
          << "Notice Date Range,"
          << "Turn Time Date Range,"
          << "Document Uploaded,"
          << "Entered vs NTV Actual Date,"
          << "Entered vs Move-Out Actual Date,"
          << "Available Date Accurate,"
          << "SKIPS - Inspection Complete,"
          << "Notes,"
          << "Errors,"
          << "Grade," 
          << "Entry Generated" // add comma if extended
          << std::endl;

    outFS << std::fixed << std::setprecision(2);

    for (auto &prop : propList())
    {
        // Write process here
        for (auto &item: prop.__ntv_audit_entries_)
        {
            row++;

            outFS << item.__property_ << ",";
            outFS << item.__bldg_unit_ << ","
                  << encloseInQuotes(item.__resident_) << ",";

            //std::string noticeVarianceStr = "=if(G" + std::to_string(row) + "-F" + std::to_string(row) + ">=0,G" + std::to_string(row) + "-F" + std::to_string(row) + ",'Grade Scale'!B1)";

            outFS << ","
                  << item.__notice_given_.asString_MMDDYYYY() << ",";

            std::string noticeVarianceStr = "=if(not(isblank(D" + std::to_string(row) + ")),E" + std::to_string(row) + "-D" + std::to_string(row) + ",'Grade Scale'!B1)";
            outFS << encloseInQuotes(noticeVarianceStr) << ",";

            outFS << item.__lease_end_date_.asString_MMDDYYYY() << ","
                  << ","
                  << item.__move_out_date_.asString_MMDDYYYY() << ","
                  << item.__move_out_reason_ << ","
                  << ((item.__early_termination_) ? "Yes," : "No,");
            outFS << ((item.__available_date_) ? item.__available_date_.asString_MMDDYYYY() : "") << ",";
            
            if ((item.__available_date_)  &&  item.__available_date_.dayOfWeek() == 0)
                outFS << "Invalid,";
            else
                outFS << ",";

            outFS << "=I" << row << "-E" << row << ",";

            if (item.__available_date_)
                outFS << "=L" << row << "-I" << row << ",";
            else
                outFS << ",";

            if (item.__document_uploaded_ == 0)
                outFS << ",";
            else
                outFS << std::to_string(item.__document_uploaded_) << ",";

            std::string entrataVsNTVDateMatch = "=if(not(isblank(D" + std::to_string(row) + ")),if(D" + std::to_string(row) + "=E" + std::to_string(row) + ",'Grade Scale'!D1,1),'Grade Scale'!B1)";
            outFS << encloseInQuotes(entrataVsNTVDateMatch) << ",";

            std::string entrataVsNTVMoveOutMatch = "=if(not(isblank(H" + std::to_string(row) + ")),if(H" + std::to_string(row) + "=I" + std::to_string(row) + ",'Grade Scale'!D1,1),'Grade Scale'!C1)";
            outFS << encloseInQuotes(entrataVsNTVMoveOutMatch) << ",";

            if (item.__available_date_accurate_ == 0)
                outFS << ",";
            else
                outFS << std::to_string(item.__available_date_accurate_) << ",";

            outFS << ","
                  << ","
                  << "=sum(P" << row << ":T" << row << ")" << ",";

            std::string gradeStr = "=if(V" + std::to_string(row) + "<=0,'Grade Scale'!A1,if(V" + std::to_string(row) + "<=2,'Grade Scale'!A2,if(V" + std::to_string(row) + "<=3,'Grade Scale'!A3,if(V" + std::to_string(row) + "<=4,'Grade Scale'!A4,'Grade Scale'!A5))))";
            outFS << encloseInQuotes(gradeStr) << ",";

            outFS << datetime(sExportDate_Forward_Slash_Format).asString_MMDDYYYY() << ",";

            outFS << std::endl;
        }
    }

    if ( fs::exists(FILENAME) )
    {
        sNumFilesGenerated += 1;
        PRINT_WRITE_FILE_SUCCESS_MSG(FILENAME);
    }
    else
    {   
        PRINT_WRITE_FILE_FAILURE_MSG(FILENAME);
        throw std::runtime_error("❌ Failed to generate file: " + FILENAME);
    }

    outFS.close();
}

#endif // __output_routines__hpp__