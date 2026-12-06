#pragma once

#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Value {
private:
    bool isNumber_;
    double number_;
    string text_;

    static constexpr double kEps = 1e-6;

public:
    Value() noexcept;
    explicit Value(double number) noexcept;
    explicit Value(string text);

    static Value parse(const string& token);
    static bool parseDoubleStrict(const string& token, double& outVal);
    static bool parseIndexStrict(const string& token, size_t& outIdx);
    static string formatToken(const string& s);
    static vector<string> tokenize(const string& line);
    static string toUpper(const string& s);

    bool isNumber() const noexcept;
    double asNumber() const noexcept;
    const string& asText() const noexcept;
    string formatForFile() const;

    bool operator==(const Value& other) const noexcept;
    bool operator!=(const Value& other) const noexcept;
    bool operator<(const Value& other) const noexcept;
    bool operator<=(const Value& other) const noexcept;
    bool operator>(const Value& other) const noexcept;
    bool operator>=(const Value& other) const noexcept;
};

ostream& operator<<(ostream& os, const Value& v);

namespace std {
template <>
struct hash<Value> {
    size_t operator()(const Value& v) const noexcept;
};
} // namespace std
