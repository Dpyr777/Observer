#include <iostream>
#include <string>
#include <list>

class IObserver {
    public:
        virtual void update(const std::string&) = 0; 
};

class ISubject {
    public:
        virtual void addObserver (IObserver*) = 0;
        virtual void removeObserver (IObserver*) = 0;
        virtual void notify(const std::string&) = 0;
};

class YouTube: public ISubject {
    public:
        YouTube (){}
        void newVideo (const std::string& str) {
            std::cout << "A new video has been released" << std::endl;
            notify(str);
        }
        void addObserver (IObserver* obs) override { subscribers_.push_back(obs); }
        void removeObserver (IObserver* obs) override { subscribers_.remove(obs); }
        void notify(const std::string& str) override {
            for (auto & subs : subscribers_) { subs->update(str); }
        }
    private:
        std::list <IObserver*> subscribers_;
};

class Subscriber: public IObserver {
    public:
        Subscriber (const std::string& name): name_ (name) {} 
        void update(const std::string& str) override {
            std::cout << name_ <<  ": Cool video with " << str << std::endl;
        }
    private:
        std::string name_;
};

class FBI: public IObserver {
    public:
        FBI () {} 
        void update(const std::string& str) override{
            std::cout <<  "FBI: Search for prohibited content!!!" << std::endl;
            if (str == "Putin") { std::cout << "AAAAAAA " << str << std::endl; }
            if (str == "Cat") { std::cout << "A cat is cool!" << std::endl; }
        }
};

int main() {
    YouTube youtube;

    Subscriber subs1("Andrey");
    Subscriber subs2("Vova");
    Subscriber subs3("Alex");

    FBI fbi;

    youtube.addObserver(&subs1);
    youtube.addObserver(&subs2);
    youtube.addObserver(&subs3);
    youtube.addObserver(&fbi);

    youtube.newVideo("Cat");
    youtube.newVideo("Putin");

    return 0;
}


