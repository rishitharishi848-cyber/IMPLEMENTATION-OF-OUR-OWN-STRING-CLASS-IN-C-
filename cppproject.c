#include <iostream>
using namespace std;

class String
{
private:
    char *data;

    int getLength() const
    {
        int i = 0;

        while (data[i] != '\0')
            i++;

        return i;
    }

    int compare(const String &s) const
    {
        int i = 0;

        while (data[i] != '\0' && s.data[i] != '\0')
        {
            if (data[i] != s.data[i])
                return data[i] - s.data[i];

            i++;
        }

        return data[i] - s.data[i];
    }

public:

    // Default Constructor
    String()
    {
        data = new char[1];
        data[0] = '\0';
    }

    // Parameterized Constructor
    String(const char *str)
    {
        int i = 0;

        while (str[i] != '\0')
            i++;

        data = new char[i + 1];

        for (int j = 0; j <= i; j++)
            data[j] = str[j];
    }

    // Copy Constructor
    String(const String &s)
    {
        int n = s.getLength();

        data = new char[n + 1];

        for (int i = 0; i <= n; i++)
            data[i] = s.data[i];
    }

    // Assignment Operator
    String& operator=(const String &s)
    {
        if (this != &s)
        {
            char *temp = new char[s.getLength() + 1];

            int i = 0;

            while (s.data[i] != '\0')
            {
                temp[i] = s.data[i];
                i++;
            }

            temp[i] = '\0';

            delete[] data;
            data = temp;
        }

        return *this;
    }

    // Addition Operator
    String operator+(const String &s) const
    {
        int n1 = getLength();
        int n2 = s.getLength();

        char *temp = new char[n1 + n2 + 1];

        int i;

        for (i = 0; i < n1; i++)
            temp[i] = data[i];

        for (int j = 0; j < n2; j++)
            temp[i++] = s.data[j];

        temp[i] = '\0';

        String result(temp);

        delete[] temp;

        return result;
    }

    // Subscript Operator
    char& operator[](int index)
    {
        return data[index];
    }

    // Comparison Operators
    bool operator==(const String &s) const
    {
        return compare(s) == 0;
    }

    bool operator!=(const String &s) const
    {
        return compare(s) != 0;
    }

    bool operator>(const String &s) const
    {
        return compare(s) > 0;
    }

    bool operator<(const String &s) const
    {
        return compare(s) < 0;
    }

    bool operator>=(const String &s) const
    {
        return compare(s) >= 0;
    }

    bool operator<=(const String &s) const
    {
        return compare(s) <= 0;
    }

    // Stream Insertion Operator
    friend ostream& operator<<(ostream &out, const String &s)
    {
        out << s.data;
        return out;
    }

    // Stream Extraction Operator
    friend istream& operator>>(istream &in, String &s)
    {
        char temp[200];

        in.width(200);
        in >> temp;

        if (in)
            s = String(temp);

        return in;
    }

    // Parameterized Constructor Demonstration
    const char* c_str() const
    {
        return data;
    }

    // Friend Function Declarations
    friend void strcpy(String&, const String&);
    friend void strncpy(String&, const String&, int);
    friend int strcmp(const String&, const String&);
    friend int strncmp(const String&, const String&, int);
    friend void strcat(String&, const String&);
    friend void strncat(String&, const String&, int);
    friend void strrev(String&);
    friend void strupr(String&);
    friend void strlwr(String&);
    friend char* strchr(const String&, char);
    friend char* strrchr(const String&, char);
    friend char* strstr(const String&, const char*);
    friend int strlen(const String&);

    // Destructor
    ~String()
    {
        delete[] data;
    }
};


// 1. strcpy
void strcpy(String &s2, const String &s1)
{
    s2 = s1;
}


// 2. strncpy
void strncpy(String &s2, const String &s1, int n)
{
    int len = s1.getLength();

    if (n > len)
        n = len;

    if (n < 0)
        n = 0;

    char *temp = new char[n + 1];

    int i;

    for (i = 0; i < n; i++)
        temp[i] = s1.data[i];

    temp[i] = '\0';

    s2 = String(temp);

    delete[] temp;
}


// 3. strcmp
int strcmp(const String &s2, const String &s1)
{
    return s2.compare(s1);
}


// 4. strncmp
int strncmp(const String &s2, const String &s1, int n)
{
    if (n <= 0)
        return 0;

    for (int i = 0; i < n; i++)
    {
        if (s2.data[i] != s1.data[i])
            return s2.data[i] - s1.data[i];

        if (s2.data[i] == '\0')
            return 0;
    }

    return 0;
}


// 5. strcat
void strcat(String &s2, const String &s1)
{
    s2 = s2 + s1;
}


// 6. strncat
void strncat(String &s2, const String &s1, int n)
{
    int a = s2.getLength();
    int b = s1.getLength();

    if (n < 0)
        n = 0;

    if (n > b)
        n = b;

    char *temp = new char[a + n + 1];

    int i;

    for (i = 0; i < a; i++)
        temp[i] = s2.data[i];

    for (int j = 0; j < n; j++)
        temp[i++] = s1.data[j];

    temp[i] = '\0';

    s2 = String(temp);

    delete[] temp;
}


// 7. strrev
void strrev(String &s)
{
    int n = s.getLength();

    for (int i = 0; i < n / 2; i++)
    {
        char temp = s.data[i];

        s.data[i] = s.data[n - 1 - i];

        s.data[n - 1 - i] = temp;
    }
}


// 8. strupr
void strupr(String &s)
{
    for (int i = 0; s.data[i] != '\0'; i++)
    {
        if (s.data[i] >= 'a' && s.data[i] <= 'z')
            s.data[i] = s.data[i] - 32;
    }
}


// 9. strlwr
void strlwr(String &s)
{
    for (int i = 0; s.data[i] != '\0'; i++)
    {
        if (s.data[i] >= 'A' && s.data[i] <= 'Z')
            s.data[i] = s.data[i] + 32;
    }
}


// 10. strchr
char* strchr(const String &s, char ch)
{
    for (int i = 0; ; i++)
    {
        if (s.data[i] == ch)
            return s.data + i;

        if (s.data[i] == '\0')
            break;
    }

    return NULL;
}


// 11. strrchr
char* strrchr(const String &s, char ch)
{
    char *result = NULL;

    for (int i = 0; ; i++)
    {
        if (s.data[i] == ch)
            result = s.data + i;

        if (s.data[i] == '\0')
            break;
    }

    return result;
}


// 12. strstr
char* strstr(const String &s, const char *sub)
{
    if (sub[0] == '\0')
        return s.data;

    for (int i = 0; s.data[i] != '\0'; i++)
    {
        int j = 0;

        while (sub[j] != '\0' &&
               s.data[i + j] != '\0' &&
               s.data[i + j] == sub[j])
        {
            j++;
        }

        if (sub[j] == '\0')
            return s.data + i;
    }

    return NULL;
}


// 13. strlen
int strlen(const String &s)
{
    return s.getLength();
}


// MAIN FUNCTION
int main()
{
    String s1, s2, s3, s4;

    int n, result, result2;
    char ch;
    char sub[200];

    cout << "Enter string 1: ";
    cin >> s1;

    cout << "Enter string 2: ";
    cin >> s2;

    // Parameterized Constructor
    String p(s1.c_str());

    // Default Constructor
    String d;

    cout << "\n===== STRING CLASS OPERATORS =====\n";

    cout << "\ns1 = " << s1;
    cout << "\ns2 = " << s2;

    // Assignment Operator
    s3 = s1;
    cout << "\nAssignment: " << s3;

    // Addition Operator
    s4 = s1 + s2;
    cout << "\nAddition: " << s4;

    // Comparison Operators
    cout << "\ns1 > s2  : " << (s1 > s2);
    cout << "\ns1 < s2  : " << (s1 < s2);
    cout << "\ns1 >= s2 : " << (s1 >= s2);
    cout << "\ns1 <= s2 : " << (s1 <= s2);
    cout << "\ns1 == s2 : " << (s1 == s2);
    cout << "\ns1 != s2 : " << (s1 != s2);

    // Constructors
    cout << "\nParameterized Constructor: " << p;
    cout << "\nDefault Constructor: " << d;

    String copy(s1);
    cout << "\nCopy Constructor: " << copy;


    cout << "\n\n===== STRING FUNCTIONS =====\n";

    // strcpy
    strcpy(s3, s1);
    cout << "\nstrcpy: " << s3;

    // strncpy
    cout << "\nEnter n value: ";
    cin >> n;

    strncpy(s3, s1, n);
    cout << "\nstrncpy: " << s3;

    // strcmp
    result = strcmp(s1, s2);

    cout << "\nstrcmp: " << result;

    if (result > 0)
        cout << "\n" << s1 << " is greater than " << s2;
    else if (result < 0)
        cout << "\n" << s1 << " is smaller than " << s2;
    else
        cout << "\nBoth strings are equal";


    // strncmp
    result2 = strncmp(s1, s2, n);

    cout << "\n\nstrncmp: " << result2;

    if (result2 > 0)
        cout << "\nFirst string is greater in first "
             << n << " characters";
    else if (result2 < 0)
        cout << "\nFirst string is smaller in first "
             << n << " characters";
    else
        cout << "\nBoth strings are equal in first "
             << n << " characters";


    // strcat
    s3 = s1;
    strcat(s3, s2);
    cout << "\n\nstrcat: " << s3;

    // strncat
    s3 = s1;
    strncat(s3, s2, n);
    cout << "\nstrncat: " << s3;

    // strrev
    s3 = s1;
    strrev(s3);
    cout << "\nstrrev: " << s3;

    // strupr
    s3 = s1;
    strupr(s3);
    cout << "\nstrupr: " << s3;

    // strlwr
    s3 = s1;
    strlwr(s3);
    cout << "\nstrlwr: " << s3;


    // strchr and strrchr
    cout << "\n\nEnter character to search: ";
    cin >> ch;

    char *first = strchr(s1, ch);
    char *last = strrchr(s1, ch);

    if (first != NULL)
        cout << "strchr: " << first;
    else
        cout << "strchr: Not present";

    if (last != NULL)
        cout << "\nstrrchr: " << last;
    else
        cout << "\nstrrchr: Not present";


    // strstr
    cout << "\n\nEnter substring to search: ";
    cin >> sub;

    if (strstr(s1, sub) != NULL)
        cout << "strstr: Found";
    else
        cout << "strstr: Not present";


    // strlen
    cout << "\nstrlen: " << strlen(s1);

    cout << "\n\n===== END OF PROGRAM =====\n";

    return 0;
}