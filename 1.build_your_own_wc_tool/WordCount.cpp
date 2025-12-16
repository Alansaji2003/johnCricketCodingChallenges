#include <iostream>
#include <fstream>
#include <string>
#include <locale>


using namespace std;

void resetStream(istream &in)
{
    //The cin.clear() function in C++ is a member function of the std::istream class, which is used to clear the error flags on the cin stream.
    in.clear();            // clear EOF
    //move the file pointer to a specific location within a file (here to begining)
    in.seekg(0, ios::beg); // rewind
}

void countWords(long &c, istream &in)
{
    c = 0;
    string word;
    while (in >> word)
    {
        c++;
    }
}

void countBytes(long &c, istream &in)
{
    c = 0;
    char ch;
    while (in.get(ch))
    {
        c++;
    }
}

void countLines(long &c, istream &in)
{
    c = 0;
    string line;
    while (getline(in, line))
    {
        c++;
    }
}

void countChars(long& cha, istream &in)
{
    cha = 0;

    char ch;
    //In C++, the MB_CUR_MAX macro expands to an integer value that represents the maximum number of bytes required to store a single multibyte character in the current locale
    if (MB_CUR_MAX == 1)
    {
        // cout << "single byte" << endl;
        while (in.get(ch))
            cha++;
    }
    else
    {
        // cout << "Multibyte" << endl;
        while (in.get(ch))
        {
            //0xC0 in binary is 11000000.
            //The bitwise AND operation masks ch to only keep the two most significant bits (MSBs), effectively clearing all other bits.The bitwise AND operation masks ch to only keep the two most significant bits (MSBs), effectively clearing all other bits.
            //0x80 in binary is 10000000.
            //A continuation byte must have its two most significant bits set to 10 (binary), which means (ch & 0xC0) will exactly equal 0x80
            //The condition (ch & 0xC0) != 0x80 will return true if the byte ch is not a valid continuation byte. This would mean it is either:
            //A lead byte of a multi-byte sequence (MSBs 110, 1110, or 11110).
            //An ASCII character (MSB is 0, e.g., 0xxxxxxx).
            //An invalid or malformed byte. 
            if ((ch & 0xC0) != 0x80)
            
                cha++;
        }
    }
}

void process(istream &in, bool &lin, bool &cha, bool &byt, bool &wor, string &filename)
{

    long l = 0;
    long c = 0; 
    long b = 0;
    long w = 0;
    if (lin)
    {
        countLines(l, in);
        resetStream(in);
    }

    if (cha)
    {
        countChars(c, in);
        resetStream(in);
    }
    if (byt)
    {
        countBytes(b, in);
        resetStream(in);
    }
    if (wor)
    {
        countWords(w, in);
        resetStream(in);
    }

    if(lin) cout << l << " ";
    if(cha) cout << c << " ";
    if(byt) cout << b << " ";
    if(wor) cout << w << " ";
    if (!filename.empty())
        cout << filename;
    cout << endl;
   
}

// char * argv[] is an array for pointers pointing to all the
// char arrays from the cammand line arguments
int main(int argc, char *argv[])
{
    //The function call setlocale(LC_CTYPE, ""); changes the character handling rules of the C++ program to use the user's default locale settings as defined by their operating system's environment variables. 
    //"" (empty string): When the locale argument is an empty string, setlocale tells the program to determine the appropriate locale from the host environment's (operating system's) settings and environment variables (like LC_CTYPE or LANG). This contrasts with the default "C" locale, which is a minimal, portable locale that assumes a basic ASCII character set and is used at program startup
    setlocale(LC_CTYPE, "");

             bool   lin = false;
             bool  cha = false;
             bool  byt = false;
             bool  wor = false;
    bool fileGiven = false;

    for (int i = 1; i < argc; i++)
    {
        // string can copy c-style strings till it sees the null terminator
        //(even though argv[i] is a pointer, it behaves like a c-style string)
        string arg = argv[i];
        if (arg[0] == '-')
        {
            if (arg[1] == 'l')
                lin = true;
            else if (arg[1] == 'w')
                wor = true;
            else if (arg[1] == 'm')
                cha = true;
            else if (arg[1] == 'c')
                byt = true;
        }
        else
        {
            fileGiven = true;

            if (!lin && !cha && !byt && !wor)
            {
                lin = true;
               cha = true;
               wor = true;
            }

            ifstream file(arg, ios::binary);
            if (!file.is_open())
            {
                cerr << "Error opening file: " << arg << endl;
                continue;
            }

            process(file, lin, cha, byt, wor, arg);
        }
    }

    if (!fileGiven)
    {
        if (!lin && !cha && !byt && !wor)
            {
               lin = true;
               cha = true;
               wor = true;
            }
        string file = "";
       process(cin, lin, cha, byt, wor, file);
    }
}