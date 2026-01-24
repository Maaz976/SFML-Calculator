#ifndef LOGIC_HPP
#define LOGIC_HPP


#include<iostream>

class Logic
{
    private:
        double currValue;
        double storedValue;
        char pendingOp;
        bool newNum;
        bool errorState;
        void compute();
    public:
        Logic();
        void pressDigit(int val);
        void pressEquals();
        void pressOperator(char oper);
        void pressClear();

        void pressSin();
        void pressCos();
        void pressTan();

        double getValue() const;
        bool hasError() const;
        std::string getDisplayText() const;
        
};


#endif