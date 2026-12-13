#include <gtest/gtest.h>

#include "../src/ini/inireader.h"
#include "../src/ini/iniutils.h"
#include "../src/ini/iniwriter.h"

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


TEST(MiangamicTest, CharMapCheck)
{
    const wchar_t* a = L"番目";
    const wchar_t* b = L"\u756A\u76EE";

    printf("%04X %04X\n",
        (unsigned int)a[0], (unsigned int)a[1]);

    printf("%04X %04X\n",
        (unsigned int)b[0], (unsigned int)b[1]);
}

TEST(MiangamicTest, WriteINITest)
{
    FILE *fp = fopen("C:\\coding\\miangamic\\test\\wtest.ini", "r+, ccs=UTF-8");
    ASSERT_NE(fp, (FILE *)NULL);
    CONFIGURE cnf = { 0 };
    ASSERT_EQ(initConfigure(&cnf), 1);
    ASSERT_EQ(addParameter(&cnf, L"NewSection", L"inAddedSection", L"suceeded"), 1);
    ASSERT_EQ(addParameter(&cnf, L"ResizeTest", L"item1", L"11番目"), 1);
    ASSERT_EQ(addParameter(&cnf, L"", L"inAnonymousSecion", L""), 1);
    printConfigure(&cnf);
    ASSERT_EQ(INIWrite(fp, &cnf), 1);
    fclose(fp);
    freeConfigure(&cnf);
}
// テスト用ヘルパー: ファイルをコピーしてテストごとにクリーンな状態を作る
static BOOL CopyTestINIFile(const wchar_t *srcPath, const wchar_t *dstPath)
{
    return CopyFileW(srcPath, dstPath, FALSE);
}

// 1. ラウンドトリップ（INIRead -> 編集・追加 -> INIWrite -> 再INIRead）テスト
TEST(MiangamicTest, RoundTripReadModifyWriteTest)
{
    const wchar_t *srcPath = L"C:\\coding\\miangamic\\test\\test.ini";
    const wchar_t *workPath = L"C:\\coding\\miangamic\\test\\wtest_roundtrip.ini";
    ASSERT_TRUE(CopyTestINIFile(srcPath, workPath));

    // Step 1: 既存のINIを丸ごと読み込む
    FILE *fp = _wfopen(workPath, L"r+, ccs=UTF-8");
    ASSERT_NE(fp, (FILE *)NULL);

    CONFIGURE cnf = { 0 };
    ASSERT_EQ(INIRead(fp, &cnf), 1);

    // Step 2: 既存キーの更新 & 新規キー・セクション追加
    ASSERT_EQ(addParameter(&cnf, L"General", L"app_name", L"Miangamic Updated"), 1);
    ASSERT_EQ(addParameter(&cnf, L"ResizeTest", L"item5", L"5番目（更新済み）"), 1);
    ASSERT_EQ(addParameter(&cnf, L"ExtraSection", L"extra_key", L"extra_value"), 1);

    // Step 3: ファイル先頭に戻して書き出し
    rewind(fp);
    ASSERT_EQ(INIWrite(fp, &cnf), 1);
    fclose(fp);
    freeConfigure(&cnf);

    // Step 4: 書き出したINIを再度読み込んで値が一致するか検証
    FILE *fpVerify = _wfopen(workPath, L"r, ccs=UTF-8");
    ASSERT_NE(fpVerify, (FILE *)NULL);

    CONFIGURE cnfVerify = { 0 };
    ASSERT_EQ(INIRead(fpVerify, &cnfVerify), 1);
    fclose(fpVerify);

    // 更新した値・追加した値・未変更の長い行がすべて正しく読めるか確認
    // ※ getParameterValue のシグネチャは実装に合わせて調整してください
    EXPECT_STREQ(getParameterValue(&cnfVerify, L"General", L"app_name"), L"Miangamic Updated");
    EXPECT_STREQ(getParameterValue(&cnfVerify, L"ResizeTest", L"item5"), L"5番目（更新済み）");
    EXPECT_STREQ(getParameterValue(&cnfVerify, L"ExtraSection", L"extra_key"), L"extra_value");
    EXPECT_STREQ(getParameterValue(&cnfVerify, L"", L"orphan_key"), L"セクション前の値");

    freeConfigure(&cnfVerify);
    // DeleteFileW(workPath);
}

// 2. インラインコメント付き行の更新 & ファイルサイズ縮小（_chsize_s）の同時テスト
TEST(MiangamicTest, InlineCommentAndShrinkFileTest)
{
    const wchar_t *srcPath = L"C:\\coding\\miangamic\\test\\test.ini";
    const wchar_t *workPath = L"C:\\coding\\miangamic\\test\\wtest_shrink.ini";
    ASSERT_TRUE(CopyTestINIFile(srcPath, workPath));

    FILE *fp = _wfopen(workPath, L"r+, ccs=UTF-8");
    ASSERT_NE(fp, (FILE *)NULL);

    CONFIGURE cnf = { 0 };
    ASSERT_EQ(initConfigure(&cnf), 1);

    // インラインコメント付きの行を更新
    ASSERT_EQ(addParameter(&cnf, L"TrimTest", L"inline_comment_key", L"更新後の値"), 1);
    // 約1200文字あった長文を極端に短い文字列に書き換えてファイルサイズを大幅に縮小させる
    ASSERT_EQ(addParameter(&cnf, L"LongLineTest", L"long_text", L"SHORT"), 1);

    ASSERT_EQ(INIWrite(fp, &cnf), 1);
    fclose(fp);
    freeConfigure(&cnf);

    // 再読み込みして、ファイル末尾に古いデータのゴミが残っていないか＆インラインコメントが維持されているか確認
    FILE *fpVerify = _wfopen(workPath, L"r, ccs=UTF-8");
    ASSERT_NE(fpVerify, (FILE *)NULL);

    CONFIGURE cnfVerify = { 0 };
    ASSERT_EQ(INIRead(fpVerify, &cnfVerify), 1);

    // 読み込んだ値でインラインコメントが切り捨てられ、「更新後の値」だけが取れていること
    EXPECT_STREQ(getParameterValue(&cnfVerify, L"TrimTest", L"inline_comment_key"), L"更新後の値");
    EXPECT_STREQ(getParameterValue(&cnfVerify, L"LongLineTest", L"long_text"), L"SHORT");
    EXPECT_STREQ(getParameterValue(&cnfVerify, L"FinalSection", L"last_key"), L"最終行（改行なしでテストする場合ここをファイル末尾にする）");

    // 生テキストとしてもインラインコメントが消えていないこと・ファイル末尾にゴミがないことを確認
    rewind(fpVerify);
    wchar_t line[1024] = { 0 };
    bool foundInlineComment = false;
    bool foundGarbage = false;
    while (fgetws(line, _countof(line), fpVerify) != NULL)
    {
        if (wcsstr(line, L"inline_comment_key=更新後の値") != NULL &&
            wcsstr(line, L"; ここは切り捨てられる想定") != NULL)
        {
            foundInlineComment = true;
        }
        if (wcsstr(line, L"END_OF_LONG_LINE") != NULL)
        {
            foundGarbage = true;
        }
    }
    EXPECT_TRUE(foundInlineComment);
    EXPECT_FALSE(foundGarbage);

    fclose(fpVerify);
    freeConfigure(&cnfVerify);
    // DeleteFileW(workPath);
}