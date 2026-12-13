#include <iostream>
#include <string>
#include <list>
class Subscriber {
    public:
        Subscriber (const std::string& name): name_ (name) {} 
        void update(const std::string& str) {
            std::cout << name_ <<  ": Cool video with " << str << std::endl;
        }
    private:
        std::string name_;
};

class FBI  {
    public:
        FBI () {} 
        void update(const std::string& str) {
            std::cout <<  "FBI: Search for prohibited content!!!" << std::endl;
            if (str == "Putin") { std::cout << "AAAAAAA " << str << std::endl; }
            if (str == "Cat") { std::cout << "A cat is cool!" << std::endl; }
        }
};

class YouTube {
    public:
        YouTube (){}
        void newVideo (const std::string& str) {
            std::cout << "A new video has been released" << std::endl;
            notify(str);
        }
        FBI* fbi = nullptr;
        Subscriber* subs1 = nullptr;
        Subscriber* subs2 = nullptr;
        Subscriber* subs3 = nullptr;

        void notify(const std::string& str) {
            if (subs1) subs1->update(str);
            if (subs2) subs2->update(str);
            if (subs3) subs3->update(str);
            if (fbi) fbi->update(str);
        }
};

int main() {
    YouTube youtube;
    Subscriber subs1("Andrey"), subs2("Vova"), subs3("Alex");
    FBI fbi;

    youtube.subs1 = &subs1;
    youtube.subs2 = &subs2;
    youtube.subs3 = &subs3;
    youtube.fbi = &fbi;

    youtube.newVideo("Cat");
    youtube.newVideo("Putin");

    return 0;
}
