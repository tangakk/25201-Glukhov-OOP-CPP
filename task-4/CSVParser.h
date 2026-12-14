//
// Created by tangakk on 08.12.2026.
//

#ifndef CPP_CSVPARSER_H
#define CPP_CSVPARSER_H
#include <ostream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include "FileReader.h"

using std::string;

template <typename... Args>
class CSVParser {
    private:
        FileReader reader;
        std::tuple<Args...> tuple;
        int skipLines;
        char column_delimiter = ',';
        char line_delimiter = '\n';
        char quote_char = '"';

        bool getline(const string &in, std::size_t &position, string &out);

        template <typename T>
        T from_string(const std::string& str);

        template <std::size_t I = 0>
        bool assign_token(std::size_t index, const std::string& token);

        void parse_line();
    public:
    CSVParser(const string &filename, int skipLines = 0);
    CSVParser(const string &filename, int skipLines, char column_delimiter, char line_delimiter, char quote_char);
    ~CSVParser();

    class Iterator {
    private:
        std::tuple<Args...> *pointer;
        CSVParser *parent;
    public:
        Iterator(std::tuple<Args...> *ptr, CSVParser *parent);

        std::tuple<Args...>& operator*();

        Iterator& operator++();

        bool operator!=(const Iterator& other) const;
    };

    Iterator begin();
    Iterator end();
};

template <std::size_t I = 0, typename Ch, typename Tr, typename... Args>
typename std::enable_if<I == sizeof...(Args), void>::type
print_tuple(std::basic_ostream<Ch, Tr>& os, std::tuple<Args...> const& t);

template <std::size_t I=0, typename Ch, typename Tr, typename... Args>
typename std::enable_if<I < sizeof...(Args), void>::type
print_tuple(std::basic_ostream<Ch, Tr>& os, std::tuple<Args...> const& t);

template<typename Ch, typename Tr, typename... Args>
std::basic_ostream<Ch, Tr>& operator<<(std::basic_ostream<Ch, Tr>& os, std::tuple<Args...> const& t);

#include "CSVParser.tpp"

#endif //CPP_CSVPARSER_H
