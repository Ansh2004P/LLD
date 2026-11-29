// A reporting service needs to export data in different formats. 
// Each format has its own rendering logic, headers, and file structure.
// New formats (Markdown, XML, Excel) might be added in the future.


#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <sstream>

using namespace std;

class Document {
    public:
        virutal ~Document() =default;
        virtual string getHeader() =0;
        virtual string getFooter() =0;
        virtual string formatRow(const vector<string>& data) =0;
        virtual string getFileExtension() =0;
};

class PdfDocument : public Document {
    string getHeader() override { return "--PDF document start--";}

    string formatRow(const vector<string>& data) override {
        string result ="| ";
        for(size_t i =0; i<data.size(); ++i) {
            result +=data[i];
            if(i<data.size()-1) 
                result+=" | ";
        }

        result +=" |";
        return result;
    }

    string getFileExtension() override { return ".pdf"};
    string getFooter() override { return "-- PDF Document end --"}
};

class HTMLDocument : public Document {
    public:
        string getHeader() override { return "<html><body><table>"; }
        
        string formatRow(const vector<string>& data) override {
            string result = "<tr>";
            for(auto& it: data) {
                result += "<td>" + cell + "</td>";
            }

            result += "</tr>";
            return result;
        }

        string getFooter() override { return "</table></body></html>"; }
        string getFileExtension() override {return ".html"};
};

class CsvDocument : public Document {
    public:
        string getHeader() override { return ""; }

        string formatRow(const vector<string>& data) override {
            string result;
            for (size_t i = 0; i < data.size(); i++) {
                result += data[i];
                if (i < data.size() - 1) result += ",";
            }
            return result;
        }

        string getFooter() override { return ""; }
        string getFileExtension() override { return ".csv"; }
};

class ExportCreator {
    public:
        virtual unique_ptr<Document> createDocument() =0;

        void exportData(const vector<vector<string>>& data) {
            auto doc =createDocument();
            cout<<"Exporting to "<< doc->getFileExtension()<<" format..."<< endl;

            string header =doc->getHeader();
            if(!header.empty())
                cout<< header <<endl;

            for(auto& it: data) {
                cout<<doc->formatRow(it)<<endl;
            }

            string footer = doc->getFooter();
            if(!footer.empty())
                cout<<footer<<endl;

            cout<<"Export complete."<<endl<<endl;
        }

        virtual ~ExportCreator() =default;
};

class PdfExportCreator : public ExportCreator {
    public:
        unique_ptr<Document> createDocument() override {
            return make_unique<PdfDocument>();
        }
};

class HTMLExportCreator : public ExportCreator {
    public:
        unique_ptr<Document> createDocument() override {
            return make_unique<HTMLDocument>();
        }
};

class CsvExportCreator : public ExportCreator {
    public:
        unique_ptr<Document> createDocument() override {
            return make_unique<CsvDocument>();
        }
};

int main() {
    vector<vector<string>> reportData = {
        {"Name", "Department", "Salary"},
        {"Alice", "Engineering", "120000"},
        {"Bob", "Marketing", "950000"},
        {"Charlie", "Design", "1050000"},
    };

    PdfExportCreator pdfExporter;
    pdfExporter.exportData(reportData);

    HTMLExportCreator htmlExporter;
    htmlExporter.exportData(reportData);

    CsvExportCreator csvExporter;
    csvExporter.exportData(reportData);

    return 0;
}