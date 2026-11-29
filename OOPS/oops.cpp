#include<bits/stdc++.h>
using namespace std;

//Interface (blueprint when same structure wale)

class FileStorage {
    public:
        virtual void save(string fileName, vector<char> data) =0;
        virtual ~FileStorage() =default;
};

class LocalDiskStorage : public FileStorage {
    public:
        void save(string fileName, vector<char> data) override {
            cout<<"Saving"<<fileName<<" to local disk"<<endl;
        }
};

class CloudStorage : public FileStorage {
    public:
        void save(string fileName, vector<char> data) override {
            cout<<"Saving"<<fileName<<" to cloud storage"<<endl;
        }
};

class BackupService {
    private:
        FileStorage* storage;
    public:
        BackupService(FileStorage storage) {
            this->storage =storage;
        }

        void backup(string fileName, vector<char> data) {
            storage->save(fileName, data);
        }
};

// Abstract class (leave some for child to implement)
// Interfaces work well when different classes need to follow the same contract. 
// But sometimes, related classes also need to share common code or state.

class ReportGenerator {
    public:
        void generate(vector<string> data) {
            string content =format(data);
            save(content);
        }

        void save(string content) {
            cout<<"Saving report: "<<content<<endl;
        }

        virtual string format(vector<string> data) =0;
        virtual ~ReportGenerator() =default;
};

class CsvReportGenerator : public ReportGenerator {
    public:
        string format(vector<string> data) override {
            string result;
            for(size_t i =0; i<data.size(); i++) {
                if(i>0)
                    result +=",";
                result +=data[i];
            }
            return result;
        }
};

class JsonReportGenerator : public ReportGenerator {
    public:
        string format(vector<string> data) override {
            string result ="[";
            for(size_t i =0; i<data.size(); ++i) {
                if(i>0)
                    result +=", ";
                result +="\""+data[i]+"\"";
            }
            return result + "]"
        }
};

// Use an interface when you want to define a contract or capability.
// Use an abstract class when closely related classes need to share common code or state.

//Association simply means that one class is connected to another. 
// In other words, one object knows about another object.

class Customer {
    private:
        string name;
        string email;

    public:
        Customer(string name, string email) {
            this->name =name;
            this->email =email;
        }
};

class Order {
    private:
        string orderId;
        Customer* customer;
    public:
        Order(string orderId, Customer* customer) {
            this->orderId =orderId;
            this->customer =customer;
        }
};

// Aggregation is a special type of association that represents a has-a relationship with weak ownership. 
// One object contains or groups other objects, but those objects can still exist independently.

class EngineeringTeam {
    private:
        string teamName;
        vector<Developer*> developers;
    public: 
        EngineeringTeam(string teamName, vector<Developer*> developers) {
            this->teamName =teamName;
            this->developers =developers;
        }
};

class Developer {
    private:
        string name;
    public:
        Developer(string name) {
            this->name =name;
        }
};

// Composition is a stricter has-a association relationship representing strong ownership.
// The child object is an important part of the parent and usually does not exist independently from it.

class OrderItem {
    private:
        string productName;
        int quantity;

    public:
        OrderItem(string productName, int quantity) {
            this->productName =productName;
            this->quantity =quantity;
        }
};

class Order {
    private:
        string orderId;
        vector<OrderItem> items;
    
    public: 
        Order(string orderId) {
            this->orderId =orderId;
        }

        void addItem(string productName, int quantity) {
            items.push(OrderItem(productName, quantity));
        }
};

