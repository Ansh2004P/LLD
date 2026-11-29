#include <bits/stdc++.h>
using namespace std;

class DatabaseService {
    public:
        virtual ~DatabaseService() =default;
        virtual string query(const string& sql) =0;
};

class RealDatabaseService : public DatabaseService {
    public:
        string query(const string& sql) override {
            cout<<"RealDB query executing " <<sql <<endl;
            this_thread::sleep_for(chrono::milliseconds(100));
            return "Result for [" +sql +"]"; 
        }
};

class CachingDatabaseProxy : public DatabaseService {
    private:
        RealDatabaseService realService;
        unordered_map<string, string> cache;

    public:
        string query(const string& sql) override {
            auto it =cache.find(sql);
            if(it!=cache.end()) {
                cout<<"CacheProxy: Cache Hit for: "<<sql <<endl;
                return it->second;
            }
            cout << "CachingProxy: Cache MISS for: " << sql << endl;
            
            string res =realService.query(sql);
            cache[sql] =res;
            return res;
        }

        void clearCache() {
            cout << "CachingProxy: Cache cleared." << endl;
            cache.clear();
        }
};

int main() {
    CachingDatabaseProxy db;

    cout << "--- First query (cache miss) ---" << endl;
    cout << db.query("SELECT * FROM users") << endl;

    cout << "\n--- Same query again (cache hit) ---" << endl;
    cout << db.query("SELECT * FROM users") << endl;

    cout << "\n--- Different query (cache miss) ---" << endl;
    cout << db.query("SELECT * FROM orders WHERE status = 'pending'") << endl;

    cout << "\n--- Clear cache and retry ---" << endl;
    db.clearCache();
    cout << db.query("SELECT * FROM users") << endl;

    return 0;
}