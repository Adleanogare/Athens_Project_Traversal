/* Exceptions file */

#include <iostream>
#include <string>

class MyExceptions {
    std::string s;
public:
    MyExceptions(std::string s = "Undefined Exception") {this->s = s;};
    ~MyExceptions() {};
    void set_exception(std::string s) {this->s = s;};
    std::string print() {return s;};
    void show() {std::cerr << s << std::endl;}
};

class ParsingException : public MyExceptions {
public:
    ParsingException(std::string s = "Undefined Parsing Exception") {set_exception("Parsing Exception : " + s);};
    ~ParsingException() {};
};

class InvalidPositionException : public MyExceptions {
public:
    InvalidPositionException(std::string s = "Undefined Invalid Position Exception") {set_exception("Invalid Position Exception : " + s);};
    ~InvalidPositionException() {};
};

class InvalidActionException : public MyExceptions {
public:
    InvalidActionException(std::string s = "Undefined Invalid Action Exception") {set_exception("Invalid Action Exception : " + s);};
    ~InvalidActionException() {};
};

/* EOF */