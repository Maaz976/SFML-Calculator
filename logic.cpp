#include "logic.hpp"
#include<cmath>
#include<sstream>

Logic::Logic() 
{
    currValue = 0.0;
    storedValue = 0.0;
    pendingOp = '\0';
    newNum = true;
    errorState = false;
}

void Logic::pressDigit(int digit)
{
    if(errorState)
    {
        return;
    }
    else if(newNum)
    {
        currValue = digit;
        newNum = false;

    }
    else
    {
        currValue = currValue*10+digit;
    }
}

void Logic::pressOperator(char oper)
{
    if(errorState)
    {
        return;
    }
    else if(pendingOp!='\0')
    {
        compute();
    }

    pendingOp = oper;
    storedValue = currValue;
    newNum = true;
    
}

void Logic::pressEquals()
{
    if (errorState)
    {
        return;
    }
    else if(pendingOp!='\0')
    {
        compute();
    }

    pendingOp = '\0';
    newNum = true;
}

void Logic::pressClear()
{
    currValue = 0.0;
    storedValue = 0.0;
    pendingOp = '\0';
    newNum = true;
    errorState = false;
}

void Logic::pressSin()
{
    if(errorState)
    {
        return;
    }

    currValue = sin(currValue);
    newNum = true;
    
}

void Logic::pressCos()
{
    if(errorState)
    {
        return;
    }

    currValue = cos(currValue);
    newNum = true;
    
}

void Logic::pressTan()
{
    if(errorState)
    {
        return;
    }
    
    currValue = tan(currValue);
    newNum = true;
    
}

double Logic::getValue() const
{
    return currValue;
}

std::string Logic::getDisplayText() const
{
    if(errorState)
    {
        return "Error";
    }

    std::ostringstream ss;
    ss << currValue;
    return ss.str();
}

bool Logic::hasError() const
{
    return errorState;
}

void Logic::compute()
{
    if(pendingOp=='+')
    {
        currValue += storedValue;
    }
    else if(pendingOp=='-')
    {
        currValue = storedValue - currValue;
    }
    else if(pendingOp=='*')
    {
        currValue*=storedValue;
    }
    else if(pendingOp=='/')
    {
        if(currValue==0)
        {
            errorState = true;
            return;
        }
        currValue = storedValue / currValue;
    }
}