#include "value.hpp"

#include <cctype>
#include <cmath>
#include <sstream>
#include <utility>

using namespace std;

Value::Value() noexcept : isNumber_(false), number_(0.0), text_() {}

Value::Value(double number) noexcept
    : isNumber_(true), number_(number), text_() {}

Value::Value(string text)
    : isNumber_(false), number_(0.0), text_(move(text)) {}

bool Value::parseDoubleStrict(const string& token, double& outVal) {
    if (token.empty()) {
        return false;
    }
    const char first = token[0];
    const bool looksNumeric = isdigit(static_cast<unsigned char>(first)) != 0 ||
                              first == '-' || first == '+' || first == '.';
    const bool hasHex = token.find('x') != string::npos ||
                        token.find('X') != string::npos;
    if (!looksNumeric || hasHex) {
        return false;
    }
    try {
        size_t pos = 0;
        const double num = stod(token, &pos);
        if (pos == token.size() && isfinite(num)) {
            outVal = num;
            return true;
        }
    } catch (...) {
    }
    return false;
}

bool Value::parseIndexStrict(const string& token, size_t& outIdx) {
    if (token.empty() || token[0] == '-') {
        return false;
    }
    try {
        size_t pos = 0;
        const unsigned long long val = stoull(token, &pos);
        if (pos == token.size()) {
            outIdx = static_cast<size_t>(val);
            return true;
        }
    } catch (...) {
    }
    return false;
}

Value Value::parse(const string& token) {
    double num = 0.0;
    if (parseDoubleStrict(token, num)) {
        return Value(num);
    }
    return Value(token);
}

string Value::formatToken(const string& s) {
    bool needQuotes = s.empty();
    for (char c : s) {
        if (isspace(static_cast<unsigned char>(c)) != 0 ||
            c == '"' || c == '\'' || c == '\\') {
            needQuotes = true;
            break;
        }
    }
    if (!needQuotes) {
        return s;
    }
    string res = "\"";
    for (char c : s) {
        if (c == '"' || c == '\\') {
            res += '\\';
        }
        res += c;
    }
    res += '"';
    return res;
}

vector<string> Value::tokenize(const string& line) {
    vector<string> tokens;
    string current;
    bool inToken = false;
    bool inQuotes = false;
    char quoteChar = '\0';

    for (size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if (inQuotes) {
            if (c == '\\' && i + 1 < line.size()) {
                current += line[++i];
            } else if (c == quoteChar) {
                inQuotes = false;
            } else {
                current += c;
            }
        } else if (isspace(static_cast<unsigned char>(c)) != 0) {
            if (inToken) {
                tokens.push_back(current);
                current.clear();
                inToken = false;
            }
        } else if (c == '"' || c == '\'') {
            inQuotes = true;
            quoteChar = c;
            inToken = true;
        } else {
            current += c;
            inToken = true;
        }
    }

    if (inToken) {
        tokens.push_back(current);
    }
    return tokens;
}

string Value::toUpper(const string& s) {
    string res = s;
    for (char& c : res) {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }
    return res;
}

bool Value::isNumber() const noexcept {
    return isNumber_;
}

double Value::asNumber() const noexcept {
    return number_;
}

const string& Value::asText() const noexcept {
    return text_;
}

string Value::formatForFile() const {
    if (isNumber_) {
        ostringstream oss;
        oss << number_;
        return oss.str();
    }
    return formatToken(text_);
}

bool Value::operator==(const Value& other) const noexcept {
    if (isNumber_ != other.isNumber_) {
        return false;
    }
    if (isNumber_) {
        return fabs(number_ - other.number_) < kEps;
    }
    return text_ == other.text_;
}

bool Value::operator!=(const Value& other) const noexcept {
    return !(*this == other);
}

bool Value::operator<(const Value& other) const noexcept {
    if (isNumber_ && other.isNumber_) {
        return number_ < other.number_;
    }
    if (!isNumber_ && !other.isNumber_) {
        return text_ < other.text_;
    }
    return isNumber_;
}

bool Value::operator<=(const Value& other) const noexcept {
    return !(other < *this);
}

bool Value::operator>(const Value& other) const noexcept {
    return other < *this;
}

bool Value::operator>=(const Value& other) const noexcept {
    return !(*this < other);
}

ostream& operator<<(ostream& os, const Value& v) {
    if (v.isNumber()) {
        os << v.asNumber();
    } else {
        os << v.asText();
    }
    return os;
}

namespace std {
size_t hash<Value>::operator()(const Value& v) const noexcept {
    if (v.isNumber()) {
        const double rounded = round(v.asNumber() * 1e6) / 1e6;
        return hash<double>{}(rounded);
    }
    return hash<string>{}(v.asText());
}
} // namespace std
