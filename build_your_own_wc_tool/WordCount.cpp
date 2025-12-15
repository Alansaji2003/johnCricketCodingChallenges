#include <iostream>
#include <fstream>
#include <string>
#include <locale>

using namespace std;

void resetStream(istream &in)
{
    in.clear();            // clear EOF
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