#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

void removeDigits(const char* source, char* result)
{
    int j = 0;

    for (int i = 0; source[i] != '\0'; i++)
    {
        if (!isdigit(static_cast< unsigned char >(source[i])))
        {
            result[j] = source[i];
            j++;
        }
    }

    result[j] = '\0';
}

int main()
{
    char* input = new char[1000000];
    char* output = new char[1000000];

    if (cin.getline(input, 1000000))
    {
        removeDigits(input, output);
        cout << output << endl;
    }
    else if (cin.fail())
    {
        cerr << "Input error" << endl;
        delete[] input;
        delete[] output;
        return 1;
    }

    delete[] input;
    delete[] output;

    return 0;
}