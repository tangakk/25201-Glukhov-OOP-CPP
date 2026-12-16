#include <sstream>

template<std::size_t I, typename Ch, typename Tr, typename... Args>
typename std::enable_if<I == sizeof...(Args), void>::type
print_tuple(std::basic_ostream<Ch, Tr> &os, std::tuple<Args...> const &t) {
    // do nothing
}

template<std::size_t I, typename Ch, typename Tr, typename... Args>
typename std::enable_if<I < sizeof...(Args), void>::type
print_tuple(std::basic_ostream<Ch, Tr> &os, std::tuple<Args...> const &t) {
    if (I < sizeof...(Args)) {
        os << std::get<I>(t);
        if (I + 1 < sizeof...(Args)) {
            os << ", ";
        }
        print_tuple<I + 1>(os, t);
    }
}

template<typename Ch, typename Tr, typename... Args>
std::basic_ostream<Ch, Tr> &operator<<(std::basic_ostream<Ch, Tr> &os, std::tuple<Args...> const &t) {
    os << '(';
    print_tuple(os, t);
    os << ')';

    return os;
}

template<typename... Args>
CSVParser<Args...>::CSVParser(const string &filename, const int skipLines)
    : reader(filename, '\n'), skipLines(skipLines) {
    tuple = std::make_tuple(Args()...);
}

template<typename... Args>
CSVParser<Args...>::CSVParser(const string &filename, const int skipLines, const char column_delimiter,
                              const char line_delimiter, const char quote_char)
    : reader(filename, line_delimiter), skipLines(skipLines), column_delimiter(column_delimiter),
      line_delimiter(line_delimiter), quote_char(quote_char) {
    tuple = std::make_tuple(Args()...);
}

template<typename... Args>
bool CSVParser<Args...>::getline(
    const string &in, std::size_t &position, string &out) {
    if (position > in.size()) {
        return false;
    }

    out.clear();

    if (position < in.size() && in[position] == quote_char) {
        ++position;
        bool closed = false;

        while (position < in.size()) {
            const char current = in[position++];
            if (current == quote_char) {
                if (position < in.size() && in[position] == quote_char) {
                    out += quote_char;
                    ++position;
                } else {
                    closed = true;
                    break;
                }
            } else {
                out += current;
            }
        }

        if (!closed) {
            throw std::invalid_argument("Unclosed quoted CSV field");
        }

        if (position < in.size() && in[position] != column_delimiter) {
            throw std::invalid_argument(
                "Unexpected character after quoted CSV field");
        }
    } else {
        while (position < in.size() && in[position] != column_delimiter) {
            if (in[position] == quote_char) {
                throw std::invalid_argument(
                    "Quote inside unquoted CSV field");
            }
            out += in[position++];
        }
    }

    ++position;
    return true;
}

template<typename... Args>
template<typename T>
T CSVParser<Args...>::from_string(const std::string &str) {
    if constexpr (std::is_same_v<T, std::string>) {
        return str;
    } else {
        std::istringstream ss(str);
        T value{};

        if (!(ss >> value)) {
            throw std::invalid_argument("Invalid CSV value: " + str);
        }

        ss >> std::ws;
        if (!ss.eof()) {
            throw std::invalid_argument("Unexpected characters in CSV value: " + str);
        }

        return value;
    }
}

template<typename... Args>
template<std::size_t I>
bool CSVParser<Args...>::assign_value(
    std::size_t index, const std::string &token) {
    if constexpr (I == sizeof...(Args)) {
        return false;
    } else {
        if (index == I) {
            using CurrentType = std::tuple_element_t<I, std::tuple<Args...> >;
            std::get<I>(tuple) = from_string<CurrentType>(token);
            return true;
        }
        return assign_value<I + 1>(index, token);
    }
}

template<typename... Args>
void CSVParser<Args...>::parse_line() {
    std::string line = reader.next();
    std::string token;
    std::size_t index = 0;
    std::size_t position = 0;

    while (getline(line, position, token)) {
        if (!assign_value(index, token)) {
            throw std::out_of_range("Too many values in CSV line: " + line);
        }
        ++index;
    }

    if (index < sizeof...(Args)) {
        throw std::out_of_range("Not enough values in CSV line: " + line);
    }
}

template<typename... Args>
CSVParser<Args...>::Iterator::Iterator(std::tuple<Args...> *ptr, CSVParser *parent)
    : pointer(ptr), parent(parent) {
}

template<typename... Args>
std::tuple<Args...> &CSVParser<Args...>::Iterator::operator*() {
    return *pointer;
}

template<typename... Args>
typename CSVParser<Args...>::Iterator &
CSVParser<Args...>::Iterator::operator++() {
    if (parent->reader.hasNext()) {
        parent->parse_line();
    } else {
        pointer = nullptr;
    }
    return *this;
}

template<typename... Args>
bool CSVParser<Args...>::Iterator::operator!=(const Iterator &other) const {
    return pointer != other.pointer;
}

template<typename... Args>
typename CSVParser<Args...>::Iterator CSVParser<Args...>::begin() {
    reader.open();
    for (int i = 0; i < skipLines; ++i) {
        reader.next();
    }
    if (!reader.hasNext()) {
        return end();
    }
    parse_line();
    return Iterator(&tuple, this);
}

template<typename... Args>
typename CSVParser<Args...>::Iterator CSVParser<Args...>::end() {
    return Iterator(nullptr, this);
}

template<typename... Args>
CSVParser<Args...>::~CSVParser() {
    reader.close();
}
