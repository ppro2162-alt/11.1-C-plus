#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>
#include <cstdio>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

// Копія функції з основного проєкту
int CountWhile(char* fname)
{
    ifstream fin(fname);
    string s;
    int k = 0;
    while (fin >> s)
        if (s == "while") k++;
    return k;
}

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        int Run(const string& content)
        {
            char fname[] = "test_tmp.txt";
            {
                ofstream fout(fname);
                fout << content;
            }
            int r = CountWhile(fname);
            remove(fname);
            return r;
        }

        TEST_METHOD(OneWord) { Assert::AreEqual(1, Run("while\n")); }
        TEST_METHOD(InSentence) { Assert::AreEqual(1, Run("hh while\n")); }
        TEST_METHOD(SeveralLines) { Assert::AreEqual(2, Run("while x\ndo while\nmeanwhile\n")); }
        TEST_METHOD(ThreeInARow) { Assert::AreEqual(3, Run("while while while\n")); }
        TEST_METHOD(NoMatches) { Assert::AreEqual(0, Run("hello world\n1\n")); }
        TEST_METHOD(EmptyFile) { Assert::AreEqual(0, Run("")); }
        TEST_METHOD(CaseSensitive) { Assert::AreEqual(0, Run("While WHILE\n")); }
        TEST_METHOD(PartOfWord) { Assert::AreEqual(0, Run("meanwhile whiles\n")); }
        TEST_METHOD(Parenthesis) { Assert::AreEqual(0, Run("while(x)\n")); }
    };
}