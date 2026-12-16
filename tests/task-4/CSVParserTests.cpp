#include "gtest/gtest.h"
#include "../../task-4/CSVParser.h"

#include <atomic>
#include <filesystem>
#include <fstream>
#include <string>
#include <tuple>
#include <vector>

namespace {
class CsvFile {
public:
    explicit CsvFile(const std::string& contents) {
        static std::atomic<unsigned int> nextId{0};
        path = std::filesystem::temp_directory_path() /
               ("csvparser_test_" + std::to_string(nextId++) + ".csv");
        std::ofstream output(path);
        output << contents;
        if (!output) {
            throw std::runtime_error("Could not create temporary CSV file");
        }
    }

    ~CsvFile() {
        std::error_code error;
        std::filesystem::remove(path, error);
    }

    const std::filesystem::path& filename() const {
        return path;
    }

private:
    std::filesystem::path path;
};
}

TEST(CSVParserTests, ParsesTypedRowsAndIteratesToEnd) {
    CsvFile file("42,3.5,hello world\n-7,0.25,second row");
    CSVParser<int, double, std::string> parser(file.filename().string());
    std::vector<std::tuple<int, double, std::string>> rows;

    for (const auto& row : parser) {
        rows.push_back(row);
    }

    ASSERT_EQ(rows.size(), 2);
    EXPECT_EQ(std::get<0>(rows[0]), 42);
    EXPECT_DOUBLE_EQ(std::get<1>(rows[0]), 3.5);
    EXPECT_EQ(std::get<2>(rows[0]), "hello world");
    EXPECT_EQ(std::get<0>(rows[1]), -7);
    EXPECT_DOUBLE_EQ(std::get<1>(rows[1]), 0.25);
    EXPECT_EQ(std::get<2>(rows[1]), "second row");
}

TEST(CSVParserTests, SkipsRequestedNumberOfLines) {
    CsvFile file("id,value\n1,first\n2,second\n");
    CSVParser<int, std::string> parser(file.filename().string(), 1);
    auto iterator = parser.begin();
    const auto& row = *iterator;

    EXPECT_EQ(std::get<0>(row), 1);
    EXPECT_EQ(std::get<1>(row), "first");
}

TEST(CSVParserTests, EmptyFileProducesNoRows) {
    CsvFile file("");
    CSVParser<int, std::string> parser(file.filename().string());

    EXPECT_FALSE(parser.begin() != parser.end());
}

TEST(CSVParserTests, InvalidValueThrows) {
    CsvFile file("not-an-int,value\n");
    CSVParser<int, std::string> parser(file.filename().string());

    EXPECT_THROW(parser.begin(), std::invalid_argument);
}

TEST(CSVParserTests, TooManyValuesThrow) {
    CsvFile file("1,two,3\n");
    CSVParser<int, std::string> parser(file.filename().string());

    EXPECT_THROW(parser.begin(), std::out_of_range);
}

TEST(CSVParserTests, TooFewValuesThrow) {
    CsvFile file("1\n");
    CSVParser<int, std::string> parser(file.filename().string());

    EXPECT_THROW(parser.begin(), std::out_of_range);
}

TEST(CSVParserTests, ParsesQuotedFieldsWithDelimitersAndEscapedQuotes) {
    CsvFile file("1,\"hello, world\",\"she said \"\"hi\"\"\"\n");
    CSVParser<int, std::string, std::string> parser(file.filename().string());

    const auto& row = *parser.begin();
    EXPECT_EQ(std::get<0>(row), 1);
    EXPECT_EQ(std::get<1>(row), "hello, world");
    EXPECT_EQ(std::get<2>(row), "she said \"hi\"");
}

TEST(CSVParserTests, PreservesEmptyFieldsIncludingTrailingField) {
    CsvFile file("1,,\n");
    CSVParser<int, std::string, std::string> parser(file.filename().string());

    const auto& row = *parser.begin();
    EXPECT_EQ(std::get<0>(row), 1);
    EXPECT_TRUE(std::get<1>(row).empty());
    EXPECT_TRUE(std::get<2>(row).empty());
}

TEST(CSVParserTests, RejectsUnclosedQuotedField) {
    CsvFile file("1,\"unfinished\n");
    CSVParser<int, std::string> parser(file.filename().string());

    EXPECT_THROW(parser.begin(), std::invalid_argument);
}

TEST(CSVParserTests, CustomDelimitersAreRespected) {
    CsvFile file("1;2|34;5|6;7");
    CSVParser<int, int> parser(file.filename().string(), 0, ';', '|', '"');

    std::vector<std::tuple<int, int>> rows;
    for (const auto& row : parser) {
        rows.push_back(row);
    }

    ASSERT_EQ(rows.size(), 3);
    EXPECT_EQ(std::get<0>(rows[0]), 1);
    EXPECT_EQ(std::get<1>(rows[0]), 2);
    EXPECT_EQ(std::get<0>(rows[1]), 34);
    EXPECT_EQ(std::get<1>(rows[1]), 5);
    EXPECT_EQ(std::get<0>(rows[2]), 6);
    EXPECT_EQ(std::get<1>(rows[2]), 7);
}