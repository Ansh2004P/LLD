#include<bits/stdc++.h>
using namespace std;

// Creational,  Behavioural, Structural

//Sometimes, an application needs exactly one shared instance of a class. Common examples include a configuration manager, logger, cache manager, or thread pool.
//  Creating multiple instances of these objects can waste resources or lead to inconsistent behavior.
//The Singleton Pattern solves this by ensuring that only one instance of a class exists, and providing a consistent way to access it.

class Singleton {
    private:
        Singleton() {}

    public:
        Singleton(const Singleton&) =delete;
        Singleton& operator =(const Singleton&) =delete;

        statis Singleton& getInstance() {
            static Singleton instance;
            return instance;
        }

        void doSomething() {
            cout<<"Singleton operation"<<endl;
        }
};

int main() {
    Singleton::getInstance().doSomething();
    return 0;
}

// builder

class HttpRequest {
    private:
        string url;
        string method;
        map<string, string> headers;
        map<string, string> queryParams;
        string body;
        int timeout;

        HttpRequest(string& url, string& method, map<string, string>& headers, 
                    map<string, string>& queryParams, string& body, int timeout) 
                    : url(url), method(method), headers(headers),
          queryParams(queryParams), body(body), timeout(timeout) {}

    public:
            string getUrl() const {
                return url;
            }

            string getMethod() const {
                return method;
            }

            void print() const {
                cout << "HttpRequest{url='" << url << "', method='" << method
                    << "', headers=" << headers.size()
                    << ", queryParams=" << queryParams.size()
                    << ", body='" << body << "', timeout=" << timeout << "}" << endl;
            }


        class Builder {
            private:
                string url;
                string method = "GET";
                map<string, string> headers;
                map<string, string> queryParams;
                string body;
                int timeout = 30000;


            public:
                Builder(const string& url) : url(url) {}

                Builder& setMethod(string& m) {
                    method =m;
                    return *this;
                }

                Builder& addHeader(const string& key, const string& value) {
                    headers[key] = value;
                    return *this;
                }

                Builder& addQueryParam(const string& key, const string& value) {
                    queryParams[key] = value;
                    return *this;
                }

                Builder& setBody(const string& b) {
                    body = b;
                    return *this;
                }

                Builder& setTimeout(int t) {
                    timeout = t;
                    return *this;
                }

                HttpRequest build() const {
                    return HttpRequest(url, method, headers, queryParams, body, timeout);
                }
        };
};


int main () {
    HttpRequest get =HttpRequest::Builder("https://api.example.com/users").build();

    return 0;
}


// Factory

class Notification {
    public:
        virtual void send(const string& msg) =0;
        virtual ~Notification() {}
};

class EmailNotification : public Notification {
    public:
        void send(const string& msg) override {
            cout<<"Sending email: "<< msg<<endl;
        }
};

class SMSNotification : public Notification {
    public:
        void send(const string& msg) override {
            cout<<"Sending sms: "<< msg<<endl;
        }
};

class PushNotification : public Notification {
    public:
        void send(const string& msg) override {
            cout<<"Sending push notificaiton: "<< msg<<endl;
        }
};

class SlackNotification : public Notification {
    public:
        void send(const string& msg) override {
            cout<<"Sending Slack message: "<< msg<<endl;
        }
};

class NotificationFactory {
    public:
        virtual unique_ptr<Notification> createNotification() =0;
        void send(const string& msg) {
            auto notification =createNotification();
            notification->send(msg);
        }

        virtual ~NotificationFactory() =default;
};

class EmailNotificationfactory : public NotificationFactory {
    public:
        unique_ptr<Notification> createNotification() override {
            return make_unique<EmailNotification>();
        }
};

class SMSNotificationfactory : public NotificationFactory {
    public:
        unique_ptr<Notification> createNotification() override {
            return make_unique<SMSNotification>();
        }
};

class PushNotificationfactory : public NotificationFactory {
    public:
        unique_ptr<Notification> createNotification() override {
            return make_unique<PushNotification>();
        }
};

class SlackNotificationfactory : public NotificationFactory {
    public:
        unique_ptr<Notification> createNotification() override {
            return make_unique<SlackNotification>();
        }
};

int main() {
    unique_ptr<NotificationFactory> factory = make_unique<EmailNotificationfactory>();
    factory->send("Welcome to the platform");

    factory = make_unique<SMSNotificationfactory>();
    factory->send("Your OTP is 123456");

    factory =make_unique<PushNotificationfactory>();
    factory->send("You have a new follower!!!");

    factory =make_unique<SlackNotificationfactory>();
    factory->send("Standu in 10 mins");

    return 0;
}