#include <gtest/gtest.h>

#include "../src/ini/inireader.h"
#include "../src/ini/iniutils.h"

#include "../src/i18nlib/i18n.h"

TEST(MiangamicTest, AlgolismTest)
{
    const wchar_t *text = L"  key=;ag";

    EXPECT_EQ(getTokenTop(text), text + 2);
    EXPECT_EQ(getCommentTop(text), text + 6);
    EXPECT_EQ(isCommentLine(text), 0);
    EXPECT_EQ(getSectionNameLen_(text), 0);
    EXPECT_EQ(getParameterKeyLen_(text), 3);
    EXPECT_EQ(getParameterValueLen_(text), 0);
}

TEST(MiangamicTest, ReadINITest)
{
    FILE *fp = fopen("C:\\coding\\miangamic\\test\\test.ini", "r");
    ASSERT_NE(fp, (FILE *)NULL);
    CONFIGURE cnf = { 0 };
    EXPECT_EQ(INIRead(fp, &cnf), 1);
    printConfigure(&cnf);
}


