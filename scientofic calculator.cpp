
#include <iostream>
#include <cmath>
#include <ctime>
#include <cstring>
#include <string>
#include <windows.h>  
using namespace std;


const double PI    = 3.14159265358979323846;
const double E_VAL = 2.71828182845904523536;
const string VERSION = "v2.0";
const int    MAX_HISTORY = 10;

string historyList[MAX_HISTORY];
int    historyCount = 0;

double memoryValue = 0.0;

int angleMode = 0;

void setColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void resetColor()  { setColor(7);  }   
void titleColor()  { setColor(11); }   
void menuColor()   { setColor(14); }   
void resultColor() { setColor(10); }   
void errorColor()  { setColor(12); }  
void infoColor()   { setColor(13); }   


void addHistory(const string &entry)
{
    if (historyCount < MAX_HISTORY)
    {
        historyList[historyCount++] = entry;
    }
    else
    {
        
        for (int i = 0; i < MAX_HISTORY - 1; i++)
            historyList[i] = historyList[i + 1];
        historyList[MAX_HISTORY - 1] = entry;
    }
}

void viewHistory()
{
    system("cls");
    titleColor();
    cout << "\n+=========================================+" << endl;
    cout << "|          CALCULATION HISTORY            |" << endl;
    cout << "+=========================================+" << endl;
    resetColor();

    if (historyCount == 0)
    {
        infoColor();
        cout << "\n  No calculations yet.\n";
        resetColor();
    }
    else
    {
        for (int i = 0; i < historyCount; i++)
        {
            menuColor();
            cout << "  " << (i + 1) << ". ";
            resultColor();
            cout << historyList[i] << endl;
        }
    }
    cout << "\n-----------------------------------------\n";
    resetColor();
}

void printResult(double result, const string &label = "Result")
{
    resultColor();
    cout << "\n-----------------------------------------" << endl;
    cout << "  " << label << endl;
    cout << endl;
    cout << "  " << result << endl;
    cout << "\n-----------------------------------------" << endl;
    resetColor();
    Beep(750, 150);   
}

void printResultStr(const string &result, const string &label = "Result")
{
    resultColor();
    cout << "\n-----------------------------------------" << endl;
    cout << "  " << label << endl;
    cout << endl;
    cout << "  " << result << endl;
    cout << "\n-----------------------------------------" << endl;
    resetColor();
}

void printError(const string &msg)
{
    errorColor();
    cout << "\n  [ERROR] " << msg << endl;
    resetColor();
}


bool continuePrompt()
{
    menuColor();
    cout << "\n  Do you want another calculation?" << endl;
    cout << "  1. Yes" << endl;
    cout << "  2. Return to Main Menu" << endl;
    cout << "  0. Exit" << endl;
    cout << "\n  Enter Choice: ";
    resetColor();

    int ch;
    while (!(cin >> ch))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        errorColor();
        cout << "  Invalid input. Enter 0, 1, or 2: ";
        resetColor();
    }

    if (ch == 1) return true;
    if (ch == 0)
    {
      
        extern void exitAnimation();
        exitAnimation();
        exit(0);
    }
    return false;  
}


double toRadians(double deg) { return deg * PI / 180.0; }
double toDegrees(double rad) { return rad * 180.0 / PI; }

double getAngleInRadians(double val)
{
    if (angleMode == 0)  
        return toRadians(val);
    return val;          
}


double doAdd(double a, double b);
double doSubtract(double a, double b);
double doMultiply(double a, double b);
double doDivide(double a, double b, bool &valid);
double doModulus(double a, double b, bool &valid);
double doPercentage(double a);


double doPower(double base, double exp);
double doSquare(double a);
double doCube(double a);
double doSqrt(double a, bool &valid);
double doCbrt(double a);


double doLog10(double a, bool &valid);
double doLn(double a, bool &valid);

double doSin(double a);
double doCos(double a);
double doTan(double a);
double doAsin(double a, bool &valid);
double doAcos(double a, bool &valid);
double doAtan(double a);


double doExp(double a);
double do10x(double a);


long long doFactorial(int n, bool &valid);


double doAbs(double a);
double doCeil(double a);
double doFloor(double a);
double doRound(double a);
double doReciprocal(double a, bool &valid);


double doMax(double a, double b);
double doMin(double a, double b);


double doAdd(double a, double b)       { return a + b; }
double doSubtract(double a, double b)  { return a - b; }
double doMultiply(double a, double b)  { return a * b; }

double doDivide(double a, double b, bool &valid)
{
    if (b == 0.0) { valid = false; return 0.0; }
    valid = true;
    return a / b;
}

double doModulus(double a, double b, bool &valid)
{
    if (b == 0.0) { valid = false; return 0.0; }
    valid = true;
    return fmod(a, b);
}

double doPercentage(double a) { return a / 100.0; }

double doPower(double base, double exp) { return pow(base, exp); }
double doSquare(double a)               { return a * a; }
double doCube(double a)                 { return a * a * a; }

double doSqrt(double a, bool &valid)
{
    if (a < 0.0) { valid = false; return 0.0; }
    valid = true;
    return sqrt(a);
}

double doCbrt(double a) { return cbrt(a); }

double doLog10(double a, bool &valid)
{
    if (a <= 0.0) { valid = false; return 0.0; }
    valid = true;
    return log10(a);
}

double doLn(double a, bool &valid)
{
    if (a <= 0.0) { valid = false; return 0.0; }
    valid = true;
    return log(a);
}

double doSin(double a) { return sin(getAngleInRadians(a)); }
double doCos(double a) { return cos(getAngleInRadians(a)); }
double doTan(double a) { return tan(getAngleInRadians(a)); }

double doAsin(double a, bool &valid)
{
    if (a < -1.0 || a > 1.0) { valid = false; return 0.0; }
    valid = true;
    double result = asin(a);
    return (angleMode == 0) ? toDegrees(result) : result;
}

double doAcos(double a, bool &valid)
{
    if (a < -1.0 || a > 1.0) { valid = false; return 0.0; }
    valid = true;
    double result = acos(a);
    return (angleMode == 0) ? toDegrees(result) : result;
}

double doAtan(double a)
{
    double result = atan(a);
    return (angleMode == 0) ? toDegrees(result) : result;
}

double doExp(double a)   { return exp(a); }
double do10x(double a)   { return pow(10.0, a); }

long long doFactorial(int n, bool &valid)
{
    if (n < 0 || n > 20) { valid = false; return 0; }
    valid = true;
    long long result = 1;
    for (int i = 2; i <= n; i++)
        result *= i;
    return result;
}

double doAbs(double a)                        { return fabs(a); }
double doCeil(double a)                       { return ceil(a); }
double doFloor(double a)                      { return floor(a); }
double doRound(double a)                      { return round(a); }

double doReciprocal(double a, bool &valid)
{
    if (a == 0.0) { valid = false; return 0.0; }
    valid = true;
    return 1.0 / a;
}

double doMax(double a, double b) { return (a > b) ? a : b; }
double doMin(double a, double b) { return (a < b) ? a : b; }


double getDouble(const string &prompt)
{
    double val;
    cout << "  " << prompt;
    while (!(cin >> val))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        errorColor();
        cout << "  Invalid number. Try again: ";
        resetColor();
    }
    return val;
}

int getInt(const string &prompt)
{
    int val;
    cout << "  " << prompt;
    while (!(cin >> val))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        errorColor();
        cout << "  Invalid integer. Try again: ";
        resetColor();
    }
    return val;
}
void printMenuHeader(const string &title)
{
    titleColor();
    cout << "\n+=========================================+" << endl;
    cout << "|  " << title;
    
    int spaces = 41 - (int)title.length() - 2;
    for (int i = 0; i < spaces; i++) cout << " ";
    cout << "|" << endl;
    cout << "+=========================================+" << endl;
    resetColor();
}

void selectAngleMode()
{
    menuColor();
    cout << "\n  Angle Mode:" << endl;
    cout << "  1. Degrees" << endl;
    cout << "  2. Radians" << endl;
    cout << "  Choice: ";
    resetColor();
    int ch;
    if (cin >> ch && ch == 2)
        angleMode = 1;
    else
        angleMode = 0;
    infoColor();
    cout << "  Mode set to: " << (angleMode == 0 ? "Degrees" : "Radians") << endl;
    resetColor();
}

void menuBasicOperations()
{
    bool again = true;
    while (again)
    {
        system("cls");
        printMenuHeader("BASIC OPERATIONS");
        menuColor();
        cout << "\n  1. Addition          (+)" << endl;
        cout << "  2. Subtraction       (-)" << endl;
        cout << "  3. Multiplication    (*)" << endl;
        cout << "  4. Division          (/)" << endl;
        cout << "  5. Modulus           (%)" << endl;
        cout << "  6. Percentage        (x/100)" << endl;
        cout << "  0. Back\n" << endl;
        cout << "  Enter Choice: ";
        resetColor();

        int ch;
        if (!(cin >> ch)) { cin.clear(); cin.ignore(1000,'\n'); continue; }
        if (ch == 0) return;

        bool valid = true;
        double a = 0, b = 0, result = 0;
        string histEntry;

        switch (ch)
        {
            case 1:
                a = getDouble("Enter first number: ");
                b = getDouble("Enter second number: ");
                result = doAdd(a, b);
                histEntry = to_string(a) + " + " + to_string(b) + " = " + to_string(result);
                printResult(result, "Addition Result");
                addHistory(histEntry);
                break;

            case 2:
                a = getDouble("Enter first number: ");
                b = getDouble("Enter second number: ");
                result = doSubtract(a, b);
                histEntry = to_string(a) + " - " + to_string(b) + " = " + to_string(result);
                printResult(result, "Subtraction Result");
                addHistory(histEntry);
                break;

            case 3:
                a = getDouble("Enter first number: ");
                b = getDouble("Enter second number: ");
                result = doMultiply(a, b);
                histEntry = to_string(a) + " * " + to_string(b) + " = " + to_string(result);
                printResult(result, "Multiplication Result");
                addHistory(histEntry);
                break;

            case 4:
                a = getDouble("Enter dividend: ");
                b = getDouble("Enter divisor: ");
                result = doDivide(a, b, valid);
                if (!valid) printError("Division by zero is undefined!");
                else
                {
                    histEntry = to_string(a) + " / " + to_string(b) + " = " + to_string(result);
                    printResult(result, "Division Result");
                    addHistory(histEntry);
                }
                break;

            case 5:
                a = getDouble("Enter dividend: ");
                b = getDouble("Enter divisor: ");
                result = doModulus(a, b, valid);
                if (!valid) printError("Modulus by zero is undefined!");
                else
                {
                    histEntry = to_string(a) + " mod " + to_string(b) + " = " + to_string(result);
                    printResult(result, "Modulus Result");
                    addHistory(histEntry);
                }
                break;

            case 6:
                a = getDouble("Enter number: ");
                result = doPercentage(a);
                histEntry = to_string(a) + "% = " + to_string(result);
                printResult(result, "Percentage Result");
                addHistory(histEntry);
                break;

            default:
                printError("Invalid choice. Please try again.");
                break;
        }
        again = continuePrompt();
    }
}

void menuScientificFunctions()
{
    bool again = true;
    while (again)
    {
        system("cls");
        printMenuHeader("SCIENTIFIC FUNCTIONS");
        menuColor();
        cout << "\n  -- Power Functions --" << endl;
        cout << "  1.  Power (x^y)" << endl;
        cout << "  2.  Square (x^2)" << endl;
        cout << "  3.  Cube (x^3)" << endl;
        cout << "  4.  Square Root" << endl;
        cout << "  5.  Cube Root" << endl;
        cout << "\n  -- Exponential Functions --" << endl;
        cout << "  6.  e^x" << endl;
        cout << "  7.  10^x" << endl;
        cout << "\n  -- Factorial --" << endl;
        cout << "  8.  Factorial (n!)" << endl;
        cout << "  0.  Back\n" << endl;
        cout << "  Enter Choice: ";
        resetColor();

        int ch;
        if (!(cin >> ch)) { cin.clear(); cin.ignore(1000,'\n'); continue; }
        if (ch == 0) return;

        bool valid = true;
        double a = 0, b = 0, result = 0;
        string histEntry;

        switch (ch)
        {
            case 1:
                a = getDouble("Enter base: ");
                b = getDouble("Enter exponent: ");
                result = doPower(a, b);
                histEntry = to_string(a) + "^" + to_string(b) + " = " + to_string(result);
                printResult(result, "Power Result");
                addHistory(histEntry);
                break;

            case 2:
                a = getDouble("Enter number: ");
                result = doSquare(a);
                histEntry = "(" + to_string(a) + ")^2 = " + to_string(result);
                printResult(result, "Square Result");
                addHistory(histEntry);
                break;

            case 3:
                a = getDouble("Enter number: ");
                result = doCube(a);
                histEntry = "(" + to_string(a) + ")^3 = " + to_string(result);
                printResult(result, "Cube Result");
                addHistory(histEntry);
                break;

            case 4:
                a = getDouble("Enter number: ");
                result = doSqrt(a, valid);
                if (!valid) printError("Cannot take square root of a negative number!");
                else
                {
                    histEntry = "sqrt(" + to_string(a) + ") = " + to_string(result);
                    printResult(result, "Square Root Result");
                    addHistory(histEntry);
                }
                break;

            case 5:
                a = getDouble("Enter number: ");
                result = doCbrt(a);
                histEntry = "cbrt(" + to_string(a) + ") = " + to_string(result);
                printResult(result, "Cube Root Result");
                addHistory(histEntry);
                break;

            case 6:
                a = getDouble("Enter x: ");
                result = doExp(a);
                histEntry = "e^" + to_string(a) + " = " + to_string(result);
                printResult(result, "e^x Result");
                addHistory(histEntry);
                break;

            case 7:
                a = getDouble("Enter x: ");
                result = do10x(a);
                histEntry = "10^" + to_string(a) + " = " + to_string(result);
                printResult(result, "10^x Result");
                addHistory(histEntry);
                break;

            case 8:
            {
                int n = getInt("Enter non-negative integer (0-20): ");
                long long fact = doFactorial(n, valid);
                if (!valid) printError("Factorial is defined only for 0-20 (to avoid overflow).");
                else
                {
                    resultColor();
                    cout << "\n-----------------------------------------" << endl;
                    cout << "  Factorial Result" << endl;
                    cout << endl;
                    cout << "  " << n << "! = " << fact << endl;
                    cout << "\n-----------------------------------------" << endl;
                    resetColor();
                    Beep(750, 150);
                    histEntry = to_string(n) + "! = " + to_string(fact);
                    addHistory(histEntry);
                }
                break;
            }

            default:
                printError("Invalid choice. Please try again.");
                break;
        }
        again = continuePrompt();
    }
}

void menuTrigonometricFunctions()
{
    bool again = true;
    while (again)
    {
        system("cls");
        printMenuHeader("TRIGONOMETRIC FUNCTIONS");
        infoColor();
        cout << "\n  Current Mode: " << (angleMode == 0 ? "DEGREES" : "RADIANS") << endl;
        resetColor();
        menuColor();
        cout << "\n  1. sin(x)" << endl;
        cout << "  2. cos(x)" << endl;
        cout << "  3. tan(x)" << endl;
        cout << "  4. asin(x)  [result in current mode]" << endl;
        cout << "  5. acos(x)  [result in current mode]" << endl;
        cout << "  6. atan(x)  [result in current mode]" << endl;
        cout << "  7. Change Angle Mode" << endl;
        cout << "  0. Back\n" << endl;
        cout << "  Enter Choice: ";
        resetColor();

        int ch;
        if (!(cin >> ch)) { cin.clear(); cin.ignore(1000,'\n'); continue; }
        if (ch == 0) return;

        bool valid = true;
        double a = 0, result = 0;
        string histEntry, unit = (angleMode == 0 ? "deg" : "rad");

        switch (ch)
        {
            case 1:
                a = getDouble("Enter angle (" + unit + "): ");
                result = doSin(a);
                histEntry = "sin(" + to_string(a) + " " + unit + ") = " + to_string(result);
                printResult(result, "sin Result");
                addHistory(histEntry);
                break;

            case 2:
                a = getDouble("Enter angle (" + unit + "): ");
                result = doCos(a);
                histEntry = "cos(" + to_string(a) + " " + unit + ") = " + to_string(result);
                printResult(result, "cos Result");
                addHistory(histEntry);
                break;

            case 3:
                a = getDouble("Enter angle (" + unit + "): ");
                result = doTan(a);
                histEntry = "tan(" + to_string(a) + " " + unit + ") = " + to_string(result);
                printResult(result, "tan Result");
                addHistory(histEntry);
                break;

            case 4:
                a = getDouble("Enter value (-1 to 1): ");
                result = doAsin(a, valid);
                if (!valid) printError("asin input must be between -1 and 1!");
                else
                {
                    histEntry = "asin(" + to_string(a) + ") = " + to_string(result) + " " + unit;
                    printResult(result, "asin Result");
                    addHistory(histEntry);
                }
                break;

            case 5:
                a = getDouble("Enter value (-1 to 1): ");
                result = doAcos(a, valid);
                if (!valid) printError("acos input must be between -1 and 1!");
                else
                {
                    histEntry = "acos(" + to_string(a) + ") = " + to_string(result) + " " + unit;
                    printResult(result, "acos Result");
                    addHistory(histEntry);
                }
                break;

            case 6:
                a = getDouble("Enter value: ");
                result = doAtan(a);
                histEntry = "atan(" + to_string(a) + ") = " + to_string(result) + " " + unit;
                printResult(result, "atan Result");
                addHistory(histEntry);
                break;

            case 7:
                selectAngleMode();
                break;

            default:
                printError("Invalid choice. Please try again.");
                break;
        }
        if (ch != 7)
            again = continuePrompt();
    }
}

void menuLogarithmicFunctions()
{
    bool again = true;
    while (again)
    {
        system("cls");
        printMenuHeader("LOGARITHMIC FUNCTIONS");
        menuColor();
        cout << "\n  1. log10(x)  - Common Logarithm" << endl;
        cout << "  2. ln(x)     - Natural Logarithm" << endl;
        cout << "  0. Back\n" << endl;
        cout << "  Enter Choice: ";
        resetColor();

        int ch;
        if (!(cin >> ch)) { cin.clear(); cin.ignore(1000,'\n'); continue; }
        if (ch == 0) return;

        bool valid = true;
        double a = 0, result = 0;
        string histEntry;

        switch (ch)
        {
            case 1:
                a = getDouble("Enter positive number: ");
                result = doLog10(a, valid);
                if (!valid) printError("Logarithm is undefined for zero or negative numbers!");
                else
                {
                    histEntry = "log10(" + to_string(a) + ") = " + to_string(result);
                    printResult(result, "log10 Result");
                    addHistory(histEntry);
                }
                break;

            case 2:
                a = getDouble("Enter positive number: ");
                result = doLn(a, valid);
                if (!valid) printError("Natural log is undefined for zero or negative numbers!");
                else
                {
                    histEntry = "ln(" + to_string(a) + ") = " + to_string(result);
                    printResult(result, "ln Result");
                    addHistory(histEntry);
                }
                break;

            default:
                printError("Invalid choice. Please try again.");
                break;
        }
        again = continuePrompt();
    }
}

void menuNumberFunctions()
{
    bool again = true;
    while (again)
    {
        system("cls");
        printMenuHeader("NUMBER FUNCTIONS");
        menuColor();
        cout << "\n  -- Number Functions --" << endl;
        cout << "  1. Absolute Value  |x|" << endl;
        cout << "  2. Ceiling         ceil(x)" << endl;
        cout << "  3. Floor           floor(x)" << endl;
        cout << "  4. Round           round(x)" << endl;
        cout << "  5. Reciprocal      1/x" << endl;
        cout << "\n  -- Comparison --" << endl;
        cout << "  6. Maximum of two numbers" << endl;
        cout << "  7. Minimum of two numbers" << endl;
        cout << "  0. Back\n" << endl;
        cout << "  Enter Choice: ";
        resetColor();

        int ch;
        if (!(cin >> ch)) { cin.clear(); cin.ignore(1000,'\n'); continue; }
        if (ch == 0) return;

        bool valid = true;
        double a = 0, b = 0, result = 0;
        string histEntry;

        switch (ch)
        {
            case 1:
                a = getDouble("Enter number: ");
                result = doAbs(a);
                histEntry = "|" + to_string(a) + "| = " + to_string(result);
                printResult(result, "Absolute Value");
                addHistory(histEntry);
                break;

            case 2:
                a = getDouble("Enter number: ");
                result = doCeil(a);
                histEntry = "ceil(" + to_string(a) + ") = " + to_string(result);
                printResult(result, "Ceiling Result");
                addHistory(histEntry);
                break;

            case 3:
                a = getDouble("Enter number: ");
                result = doFloor(a);
                histEntry = "floor(" + to_string(a) + ") = " + to_string(result);
                printResult(result, "Floor Result");
                addHistory(histEntry);
                break;

            case 4:
                a = getDouble("Enter number: ");
                result = doRound(a);
                histEntry = "round(" + to_string(a) + ") = " + to_string(result);
                printResult(result, "Round Result");
                addHistory(histEntry);
                break;

            case 5:
                a = getDouble("Enter number: ");
                result = doReciprocal(a, valid);
                if (!valid) printError("Reciprocal of zero is undefined!");
                else
                {
                    histEntry = "1/" + to_string(a) + " = " + to_string(result);
                    printResult(result, "Reciprocal Result");
                    addHistory(histEntry);
                }
                break;

            case 6:
                a = getDouble("Enter first number: ");
                b = getDouble("Enter second number: ");
                result = doMax(a, b);
                histEntry = "max(" + to_string(a) + ", " + to_string(b) + ") = " + to_string(result);
                printResult(result, "Maximum");
                addHistory(histEntry);
                break;

            case 7:
                a = getDouble("Enter first number: ");
                b = getDouble("Enter second number: ");
                result = doMin(a, b);
                histEntry = "min(" + to_string(a) + ", " + to_string(b) + ") = " + to_string(result);
                printResult(result, "Minimum");
                addHistory(histEntry);
                break;

            default:
                printError("Invalid choice. Please try again.");
                break;
        }
        again = continuePrompt();
    }
}

void menuMemory()
{
    bool again = true;
    while (again)
    {
        system("cls");
        printMenuHeader("MEMORY FUNCTIONS");
        infoColor();
        cout << "\n  Current Memory: " << memoryValue << endl;
        resetColor();
        menuColor();
        cout << "\n  1. M+  (Add to Memory)" << endl;
        cout << "  2. M-  (Subtract from Memory)" << endl;
        cout << "  3. MR  (Recall Memory)" << endl;
        cout << "  4. MC  (Clear Memory)" << endl;
        cout << "  0. Back\n" << endl;
        cout << "  Enter Choice: ";
        resetColor();

        int ch;
        if (!(cin >> ch)) { cin.clear(); cin.ignore(1000,'\n'); continue; }
        if (ch == 0) return;

        double a = 0;

        switch (ch)
        {
            case 1:
                a = getDouble("Enter value to add to memory: ");
                memoryValue += a;
                infoColor();
                cout << "\n  Memory updated: " << memoryValue << endl;
                resetColor();
                addHistory("M+ " + to_string(a) + " => Memory = " + to_string(memoryValue));
                break;

            case 2:
                a = getDouble("Enter value to subtract from memory: ");
                memoryValue -= a;
                infoColor();
                cout << "\n  Memory updated: " << memoryValue << endl;
                resetColor();
                addHistory("M- " + to_string(a) + " => Memory = " + to_string(memoryValue));
                break;

            case 3:
                printResult(memoryValue, "Memory Recall (MR)");
                addHistory("MR = " + to_string(memoryValue));
                break;

            case 4:
                memoryValue = 0.0;
                infoColor();
                cout << "\n  Memory cleared." << endl;
                resetColor();
                addHistory("MC (Memory Cleared)");
                break;

            default:
                printError("Invalid choice. Please try again.");
                break;
        }
        again = continuePrompt();
    }
}

void showAbout()
{
    system("cls");
    titleColor();
    cout << "\n+==============================================+" << endl;
    cout << "|              ABOUT THIS PROGRAM              |" << endl;
    cout << "+==============================================+" << endl;
    resetColor();

    infoColor();
    cout << "\n  Name    : Scientific Calculator" << endl;
    cout << "  Version : " << VERSION << endl;
    cout << "  Course  : Programming Fundamentals" << endl;
    cout << "  Lang    : C++ (Standard Libraries Only)" << endl;
    cout << "  Platform: Windows Console" << endl;
    cout << "\n  Features:" << endl;
    cout << "    * Basic Arithmetic Operations" << endl;
    cout << "    * Power & Exponential Functions" << endl;
    cout << "    * Trigonometric Functions (Deg/Rad)" << endl;
    cout << "    * Logarithmic Functions" << endl;
    cout << "    * Number & Comparison Functions" << endl;
    cout << "    * Memory (M+, M-, MR, MC)" << endl;
    cout << "    * Last 10 Calculations History" << endl;
    cout << "    * Input Validation & Error Handling" << endl;
    cout << "\n  Developer : Programming Fundamentals Student" << endl;
    cout << "\n-----------------------------------------\n" << endl;
    resetColor();

    cout << "  Press Enter to return...";
    cin.ignore(1000, '\n');
    cin.get();
}

void showHelp()
{
    system("cls");
    titleColor();
    cout << "\n+==============================================+" << endl;
    cout << "|                  HELP GUIDE                  |" << endl;
    cout << "+==============================================+" << endl;
    resetColor();

    menuColor();
    cout << "\n  BASIC OPERATIONS:" << endl;
    resetColor();
    cout << "    + - * /  : Standard arithmetic" << endl;
    cout << "    Modulus  : Remainder after division" << endl;
    cout << "    %        : Converts number to decimal fraction" << endl;

    menuColor();
    cout << "\n  SCIENTIFIC:" << endl;
    resetColor();
    cout << "    x^y      : x raised to the power y" << endl;
    cout << "    sqrt(x)  : Square root (x must be >= 0)" << endl;
    cout << "    cbrt(x)  : Cube root (works for negatives)" << endl;
    cout << "    e^x      : Euler's number raised to x" << endl;
    cout << "    10^x     : 10 raised to the power x" << endl;
    cout << "    n!       : Product of all integers from 1 to n (0-20)" << endl;

    menuColor();
    cout << "\n  TRIGONOMETRY:" << endl;
    resetColor();
    cout << "    sin/cos/tan     : Standard trig functions" << endl;
    cout << "    asin/acos/atan  : Inverse trig (input range for asin/acos: -1 to 1)" << endl;
    cout << "    Angle Mode      : Choose Degrees or Radians" << endl;

    menuColor();
    cout << "\n  LOGARITHMS:" << endl;
    resetColor();
    cout << "    log10(x) : Common log base 10 (x > 0)" << endl;
    cout << "    ln(x)    : Natural log base e  (x > 0)" << endl;

    menuColor();
    cout << "\n  NUMBER FUNCTIONS:" << endl;
    resetColor();
    cout << "    |x|      : Absolute (positive) value" << endl;
    cout << "    ceil(x)  : Smallest integer >= x" << endl;
    cout << "    floor(x) : Largest integer  <= x" << endl;
    cout << "    round(x) : Nearest integer" << endl;
    cout << "    1/x      : Reciprocal (x cannot be 0)" << endl;

    menuColor();
    cout << "\n  MEMORY:" << endl;
    resetColor();
    cout << "    M+  : Add value to memory" << endl;
    cout << "    M-  : Subtract value from memory" << endl;
    cout << "    MR  : Display memory value" << endl;
    cout << "    MC  : Reset memory to zero" << endl;

    cout << "\n-----------------------------------------\n";
    cout << "  Press Enter to return...";
    cin.ignore(1000, '\n');
    cin.get();
}

void exitAnimation()
{
    system("cls");
    titleColor();
    cout << "\n  Saving History";
    for (int i = 0; i < 3; i++) { Sleep(300); cout << "."; }
    cout << endl;

    Sleep(400);
    infoColor();
    cout << "\n  Thank You For Using" << endl;
    Sleep(200);
    titleColor();
    cout << "\n  ==========================" << endl;
    cout << "    SCIENTIFIC CALCULATOR" << endl;
    cout << "  ==========================" << endl;
    Sleep(300);
    infoColor();
    cout << "\n  Good Bye!" << endl;
    Sleep(400);

    menuColor();
    cout << "\n  Closing";
    for (int i = 0; i < 3; i++) { Sleep(400); cout << "."; cout.flush(); }
    cout << endl;
    Sleep(300);
    resetColor();
}

void loadingAnimation()
{
    system("cls");
    titleColor();
    cout << "\n  #######################################" << endl;
    cout << "          SCIENTIFIC CALCULATOR" << endl;
    cout << "  #######################################\n" << endl;
    resetColor();

    menuColor();
    string dots = "";
    for (int i = 1; i <= 5; i++)
    {
        dots += ".";
        cout << "  Loading" << dots << endl;
        Sleep(300);
    }

    infoColor();
    cout << "\n  Please Wait...\n" << endl;
    Sleep(500);
    resetColor();
}

void welcomeScreen()
{
    system("cls");
    titleColor();

    // ASCII Art Title
    cout << "\n";
    cout << "   ____  _     ___ _____ _   _ _____ ___ _____ ___ ____" << endl;
    cout << "  / ___|| |   |_ _| ____| \\ | |_   _|_ _|  ___|_ _/ ___|" << endl;
    cout << " _\\___ \\| |    | ||  _| |  \\| | | |  | || |_   | | |" << endl;
    cout << " |___) || |___ | || |___| |\\  | | |  | ||  _|  | | |___" << endl;
    cout << " |____/ |_____|___|_____|_| \\_| |_| |___|_|   |___\\____|" << endl;
    cout << endl;

    cout << "  ============================================" << endl;
    cout << "           SCIENTIFIC CALCULATOR" << endl;
    cout << "  ============================================" << endl;
    cout << endl;

    infoColor();
    cout << "   Developed by:Arslan Nadeem" << endl;
    cout << "   Programming Fundamentals Project" << endl;
    cout << "   " << VERSION << endl;
    cout << endl;

    titleColor();
    cout << "  ============================================" << endl;
    resetColor();

    // Typing effect for tagline
    string tagline = "   Your smart, all-in-one console calculator!";
    for (int i = 0; i < (int)tagline.size(); i++)
    {
        menuColor();
        cout << tagline[i];
        cout.flush();
        Sleep(30);
    }
    cout << endl;
    resetColor();

    Sleep(600);
}

void showQuote()
{
    const string quotes[] = {
        "  \"Mathematics is the language of the universe.\"",
        "  \"Pure mathematics is the poetry of logical ideas.\" - Einstein",
        "  \"Without mathematics, there is nothing you can do.\"",
        "  \"Numbers rule the universe.\" - Pythagoras",
        "  \"Equipped with his five senses, man explores the universe.\"",
        "  \"The only way to learn mathematics is to do mathematics.\"",
    };
    const int total = 6;

    srand((unsigned int)time(0));
    int idx = rand() % total;

    infoColor();
    cout << "\n  Today's Quote:" << endl;
    menuColor();
    cout << quotes[idx] << endl;
    resetColor();
    Sleep(1200);
}

void showDateTime()
{
    time_t now = time(0);
    char buffer[64];
    struct tm* localTime = localtime(&now);
    strftime(buffer, sizeof(buffer), "%A, %d %B %Y  |  %H:%M:%S", localTime);
    infoColor();
    cout << "  " << buffer << endl;
    resetColor();
}

void mainMenu()
{
    while (true)
    {
        system("cls");
        titleColor();
        cout << "\n  +=======================================+" << endl;
        cout << "  |              MAIN MENU                |" << endl;
        cout << "  +=======================================+" << endl;
        resetColor();

        showDateTime();

        menuColor();
        cout << "\n  1.  Basic Operations" << endl;
        cout << "  2.  Scientific Functions" << endl;
        cout << "  3.  Trigonometric Functions" << endl;
        cout << "  4.  Logarithmic Functions" << endl;
        cout << "  5.  Number Functions" << endl;
        cout << "  6.  Memory" << endl;
        cout << "  7.  View History" << endl;
        cout << "  8.  Clear Screen" << endl;
        cout << "  9.  Help" << endl;
        cout << "  10. About" << endl;
        cout << "  0.  Exit" << endl;
        cout << "\n  Enter Choice: ";
        resetColor();

        int ch;
        if (!(cin >> ch))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            printError("Please enter a valid number.");
            Sleep(600);
            continue;
        }

        switch (ch)
        {
            case 1:  menuBasicOperations();       break;
            case 2:  menuScientificFunctions();   break;
            case 3:  menuTrigonometricFunctions(); break;
            case 4:  menuLogarithmicFunctions();  break;
            case 5:  menuNumberFunctions();       break;
            case 6:  menuMemory();                break;
            case 7:  viewHistory();
                     cout << "\n  Press Enter to continue...";
                     cin.ignore(1000,'\n'); cin.get();
                     break;
            case 8:  system("cls"); break;
            case 9:  showHelp();   break;
            case 10: showAbout();  break;
            case 0:
                exitAnimation();
                return;
            default:
                printError("Invalid choice. Please enter 0-10.");
                Sleep(600);
                break;
        }
    }
}

int main()
{
    
    SetConsoleTitle(TEXT("Scientific Calculator"));

    loadingAnimation();
    welcomeScreen();
    showQuote();

    infoColor();
    cout << "\n  Press Enter to continue to the Main Menu...";
    resetColor();
    cin.ignore(1000, '\n');
    cin.get();

    mainMenu();

    return 0;
}
