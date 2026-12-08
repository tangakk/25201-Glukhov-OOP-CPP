//
// Created by tangakk on 08.12.2026.
//

#ifndef CPP_CSVPARSER_H
#define CPP_CSVPARSER_H
#include <ostream>

class CSVParser {
};

template <std::size_t I = 0, typename Ch, typename Tr, typename... Args>
typename std::enable_if<I == sizeof...(Args), void>::type
print_tuple(std::basic_ostream<Ch, Tr>& os, std::tuple<Args...> const& t) {
    // do nothing
}

template <std::size_t I=0, typename Ch, typename Tr, typename... Args>
typename std::enable_if<I < sizeof...(Args), void>::type
print_tuple(std::basic_ostream<Ch, Tr>& os, std::tuple<Args...> const& t) {
    if (I < sizeof...(Args)) {
        os << std::get<I>(t);
        if (I + 1 < sizeof...(Args)) {
            os << ", ";
        }
        print_tuple<I + 1>(os, t);
    }
}

template<typename Ch, typename Tr, typename... Args>
std::basic_ostream<Ch, Tr>& operator<<(std::basic_ostream<Ch, Tr>& os, std::tuple<Args...> const& t) {
    os << '(';
    print_tuple(os, t);
    os << ')';

    return os;
}

#endif //CPP_CSVPARSER_H
