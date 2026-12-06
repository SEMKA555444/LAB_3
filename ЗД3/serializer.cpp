#include "serializer.hpp"

#include <cctype>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

// ==================== BinarySerializer ====================

void BinarySerializer::writeU8(ostream& os, uint8_t val) {
    const char ch = static_cast<char>(val);
    os.write(&ch, 1);
}

void BinarySerializer::writeU32(ostream& os, uint32_t val) {
    for (int i = 0; i < 4; ++i) {
        writeU8(os, static_cast<uint8_t>((val >> (i * 8)) & 0xFFU));
    }
}

void BinarySerializer::writeF64(ostream& os, double val) {
    uint64_t bits = 0;
    memcpy(&bits, &val, sizeof(double));
    for (int i = 0; i < 8; ++i) {
        writeU8(os, static_cast<uint8_t>((bits >> (i * 8)) & 0xFFULL));
    }
}

void BinarySerializer::writeString(ostream& os, const string& s) {
    writeU32(os, static_cast<uint32_t>(s.size()));
    if (!s.empty()) {
        os.write(s.data(), static_cast<streamsize>(s.size()));
    }
}

void BinarySerializer::writeValue(ostream& os, const Value& v) {
    if (v.isNumber()) {
        writeU8(os, 0);
        writeF64(os, v.asNumber());
    } else {
        writeU8(os, 1);
        writeString(os, v.asText());
    }
}

bool BinarySerializer::readU8(istream& is, uint8_t& out) {
    char ch = 0;
    if (!is.read(&ch, 1)) {
        return false;
    }
    out = static_cast<uint8_t>(static_cast<unsigned char>(ch));
    return true;
}

bool BinarySerializer::readU32(istream& is, uint32_t& out) {
    uint32_t acc = 0;
    for (int i = 0; i < 4; ++i) {
        uint8_t b = 0;
        if (!readU8(is, b)) {
            return false;
        }
        acc |= static_cast<uint32_t>(b) << (i * 8);
    }
    out = acc;
    return true;
}

bool BinarySerializer::readF64(istream& is, double& out) {
    uint64_t bits = 0;
    for (int i = 0; i < 8; ++i) {
        uint8_t b = 0;
        if (!readU8(is, b)) {
            return false;
        }
        bits |= static_cast<uint64_t>(b) << (i * 8);
    }
    memcpy(&out, &bits, sizeof(double));
    return true;
}

bool BinarySerializer::readString(istream& is, string& out) {
    uint32_t len = 0;
    if (!readU32(is, len)) {
        return false;
    }
    out.assign(len, '\0');
    if (len > 0) {
        if (!is.read(&out[0], static_cast<streamsize>(len))) {
            return false;
        }
    }
    return true;
}

bool BinarySerializer::readValue(istream& is, Value& out) {
    uint8_t tag = 0;
    if (!readU8(is, tag)) {
        return false;
    }
    if (tag == 0) {
        double d = 0.0;
        if (!readF64(is, d)) {
            return false;
        }
        out = Value(d);
        return true;
    }
    if (tag == 1) {
        string s;
        if (!readString(is, s)) {
            return false;
        }
        out = Value(s);
        return true;
    }
    return false;
}

bool BinarySerializer::serializeArray(ostream& os, const Array<Value>& arr) {
    const vector<Value> items = arr.toVector();
    writeU32(os, static_cast<uint32_t>(items.size()));
    for (const Value& v : items) {
        writeValue(os, v);
    }
    return os.good();
}

bool BinarySerializer::deserializeArray(istream& is, Array<Value>& arr) {
    arr.clear();
    uint32_t len = 0;
    if (!readU32(is, len)) return false;
    arr.reserve(len);
    for (uint32_t i = 0; i < len; ++i) {
        Value v;
        if (!readValue(is, v)) return false;
        arr.pushBack(v);
    }
    return true;
}

bool BinarySerializer::serializeOneLinkedList(ostream& os, const OneLinkedList<Value>& list) {
    const vector<Value> items = list.toVector();
    writeU32(os, static_cast<uint32_t>(items.size()));
    for (const Value& v : items) {
        writeValue(os, v);
    }
    return os.good();
}

bool BinarySerializer::deserializeOneLinkedList(istream& is, OneLinkedList<Value>& list) {
    list.clear();
    uint32_t len = 0;
    if (!readU32(is, len)) return false;
    for (uint32_t i = 0; i < len; ++i) {
        Value v;
        if (!readValue(is, v)) return false;
        list.pushBack(v);
    }
    return true;
}

bool BinarySerializer::serializeDoublyLinkedList(ostream& os, const DoublyLinkedList<Value>& list) {
    const vector<Value> items = list.toVector();
    writeU32(os, static_cast<uint32_t>(items.size()));
    for (const Value& v : items) {
        writeValue(os, v);
    }
    return os.good();
}

bool BinarySerializer::deserializeDoublyLinkedList(istream& is, DoublyLinkedList<Value>& list) {
    list.clear();
    uint32_t len = 0;
    if (!readU32(is, len)) return false;
    for (uint32_t i = 0; i < len; ++i) {
        Value v;
        if (!readValue(is, v)) return false;
        list.pushBack(v);
    }
    return true;
}

bool BinarySerializer::serializeStack(ostream& os, const Stack<Value>& st) {
    const vector<Value> items = st.toVectorBottomToTop();
    writeU32(os, static_cast<uint32_t>(items.size()));
    for (const Value& v : items) {
        writeValue(os, v);
    }
    return os.good();
}

bool BinarySerializer::deserializeStack(istream& is, Stack<Value>& st) {
    st.clear();
    uint32_t len = 0;
    if (!readU32(is, len)) return false;
    for (uint32_t i = 0; i < len; ++i) {
        Value v;
        if (!readValue(is, v)) return false;
        st.push(v);
    }
    return true;
}

bool BinarySerializer::serializeQueue(ostream& os, const Queue<Value>& q) {
    const vector<Value> items = q.toVector();
    writeU32(os, static_cast<uint32_t>(items.size()));
    for (const Value& v : items) {
        writeValue(os, v);
    }
    return os.good();
}

bool BinarySerializer::deserializeQueue(istream& is, Queue<Value>& q) {
    q.clear();
    uint32_t len = 0;
    if (!readU32(is, len)) return false;
    for (uint32_t i = 0; i < len; ++i) {
        Value v;
        if (!readValue(is, v)) return false;
        q.push(v);
    }
    return true;
}

bool BinarySerializer::serializeHashTable(ostream& os, const HashTable<string, Value>& ht) {
    const uint8_t modeByte = (ht.collisionMode() == CollisionMode::LinearProbing) ? 0 : 1;
    writeU8(os, modeByte);
    writeU32(os, static_cast<uint32_t>(ht.capacity()));
    const vector<pair<string, Value>> kvs = ht.entries();
    writeU32(os, static_cast<uint32_t>(kvs.size()));
    for (const auto& kv : kvs) {
        writeString(os, kv.first);
        writeValue(os, kv.second);
    }
    return os.good();
}

bool BinarySerializer::deserializeHashTable(istream& is, HashTable<string, Value>& ht) {
    uint8_t modeByte = 1;
    uint32_t cap = 17;
    uint32_t count = 0;
    if (!readU8(is, modeByte) || !readU32(is, cap) || !readU32(is, count)) {
        return false;
    }
    const CollisionMode mode = (modeByte == 0)
                                   ? CollisionMode::LinearProbing
                                   : CollisionMode::DoubleHashing;
    ht = HashTable<string, Value>(cap > 2 ? cap : 17, mode);
    for (uint32_t i = 0; i < count; ++i) {
        string k;
        Value v;
        if (!readString(is, k) || !readValue(is, v)) {
            return false;
        }
        ht.insert(k, v);
    }
    return true;
}

bool BinarySerializer::serializeTree(ostream& os, const CompleteBinaryTree& tree) {
    const vector<double> items = tree.toBfsVector();
    writeU32(os, static_cast<uint32_t>(items.size()));
    for (double d : items) {
        writeF64(os, d);
    }
    return os.good();
}

bool BinarySerializer::deserializeTree(istream& is, CompleteBinaryTree& tree) {
    tree.clear();
    uint32_t count = 0;
    if (!readU32(is, count)) return false;
    for (uint32_t i = 0; i < count; ++i) {
        double d = 0.0;
        if (!readF64(is, d)) return false;
        tree.insert(d);
    }
    return true;
}

bool BinarySerializer::saveDatabase(const Database& db, const string& filename) {
    ofstream out(filename, ios::binary);
    if (!out.is_open()) {
        return false;
    }
    out.write("LR3B", 4);
    writeU8(out, 1); // version 1

    writeU32(out, static_cast<uint32_t>(db.arrays().size()));
    for (const auto& kv : db.arrays()) {
        writeString(out, kv.first);
        serializeArray(out, kv.second);
    }

    writeU32(out, static_cast<uint32_t>(db.singleLists().size()));
    for (const auto& kv : db.singleLists()) {
        writeString(out, kv.first);
        serializeOneLinkedList(out, kv.second);
    }

    writeU32(out, static_cast<uint32_t>(db.doubleLists().size()));
    for (const auto& kv : db.doubleLists()) {
        writeString(out, kv.first);
        serializeDoublyLinkedList(out, kv.second);
    }

    writeU32(out, static_cast<uint32_t>(db.stacks().size()));
    for (const auto& kv : db.stacks()) {
        writeString(out, kv.first);
        serializeStack(out, kv.second);
    }

    writeU32(out, static_cast<uint32_t>(db.queues().size()));
    for (const auto& kv : db.queues()) {
        writeString(out, kv.first);
        serializeQueue(out, kv.second);
    }

    writeU32(out, static_cast<uint32_t>(db.hashTables().size()));
    for (const auto& kv : db.hashTables()) {
        writeString(out, kv.first);
        serializeHashTable(out, kv.second);
    }

    writeU32(out, static_cast<uint32_t>(db.trees().size()));
    for (const auto& kv : db.trees()) {
        writeString(out, kv.first);
        serializeTree(out, kv.second);
    }

    return out.good();
}

bool BinarySerializer::loadDatabase(Database& db, const string& filename) {
    ifstream in(filename, ios::binary);
    if (!in.is_open()) {
        return false;
    }

    char magic[4] = {};
    if (!in.read(magic, 4) || memcmp(magic, "LR3B", 4) != 0) {
        return false;
    }
    uint8_t version = 0;
    if (!readU8(in, version) || version != 1) {
        return false;
    }

    db.clearAll();

    uint32_t cnt = 0;
    if (!readU32(in, cnt)) return false;
    for (uint32_t i = 0; i < cnt; ++i) {
        string name;
        if (!readString(in, name)) return false;
        if (!deserializeArray(in, db.getOrCreateArray(name))) return false;
    }

    if (!readU32(in, cnt)) return false;
    for (uint32_t i = 0; i < cnt; ++i) {
        string name;
        if (!readString(in, name)) return false;
        if (!deserializeOneLinkedList(in, db.getOrCreateSingleList(name))) return false;
    }

    if (!readU32(in, cnt)) return false;
    for (uint32_t i = 0; i < cnt; ++i) {
        string name;
        if (!readString(in, name)) return false;
        if (!deserializeDoublyLinkedList(in, db.getOrCreateDoubleList(name))) return false;
    }

    if (!readU32(in, cnt)) return false;
    for (uint32_t i = 0; i < cnt; ++i) {
        string name;
        if (!readString(in, name)) return false;
        if (!deserializeStack(in, db.getOrCreateStack(name))) return false;
    }

    if (!readU32(in, cnt)) return false;
    for (uint32_t i = 0; i < cnt; ++i) {
        string name;
        if (!readString(in, name)) return false;
        if (!deserializeQueue(in, db.getOrCreateQueue(name))) return false;
    }

    if (!readU32(in, cnt)) return false;
    for (uint32_t i = 0; i < cnt; ++i) {
        string name;
        if (!readString(in, name)) return false;
        HashTable<string, Value> ht;
        if (!deserializeHashTable(in, ht)) return false;
        db.getOrCreateHashTable(name, ht.collisionMode()) = move(ht);
    }

    if (!readU32(in, cnt)) return false;
    for (uint32_t i = 0; i < cnt; ++i) {
        string name;
        if (!readString(in, name)) return false;
        if (!deserializeTree(in, db.getOrCreateTree(name))) return false;
    }

    return true;
}

// ==================== TextSerializer ====================

string TextSerializer::escapeString(const string& s) {
    string out = "\"";
    for (char c : s) {
        switch (c) {
            case '\\': out += "\\\\"; break;
            case '"': out += "\\\""; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out += c; break;
        }
    }
    out += '"';
    return out;
}

string TextSerializer::formatTypedValue(const Value& v) {
    if (v.isNumber()) {
        ostringstream oss;
        oss << "N:" << setprecision(15) << v.asNumber();
        return oss.str();
    }
    return "S:" + escapeString(v.asText());
}

bool TextSerializer::parseQuotedString(const string& token, string& out) {
    if (token.size() < 2 || token.front() != '"' || token.back() != '"') {
        return false;
    }
    out.clear();
    for (size_t i = 1; i + 1 < token.size(); ++i) {
        const char c = token[i];
        if (c == '\\' && i + 2 < token.size()) {
            const char esc = token[++i];
            switch (esc) {
                case '\\': out += '\\'; break;
                case '"': out += '"'; break;
                case 'n': out += '\n'; break;
                case 'r': out += '\r'; break;
                case 't': out += '\t'; break;
                default: out += esc; break;
            }
        } else {
            out += c;
        }
    }
    return true;
}

bool TextSerializer::parseTypedValue(const string& token, Value& out) {
    if (token.rfind("N:", 0) == 0) {
        double d = 0.0;
        if (!Value::parseDoubleStrict(token.substr(2), d)) {
            return false;
        }
        out = Value(d);
        return true;
    }
    if (token.rfind("S:", 0) == 0) {
        string s;
        if (!parseQuotedString(token.substr(2), s)) {
            return false;
        }
        out = Value(s);
        return true;
    }
    return false;
}

vector<string> TextSerializer::splitTokens(const string& line) {
    vector<string> tokens;
    string cur;
    bool inToken = false;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if (inQuotes) {
            cur += c;
            if (c == '\\' && i + 1 < line.size()) {
                cur += line[++i];
            } else if (c == '"') {
                inQuotes = false;
            }
        } else if (isspace(static_cast<unsigned char>(c)) != 0) {
            if (inToken) {
                tokens.push_back(cur);
                cur.clear();
                inToken = false;
            }
        } else {
            if (c == '"') {
                inQuotes = true;
            }
            cur += c;
            inToken = true;
        }
    }
    if (inToken) {
        tokens.push_back(cur);
    }
    return tokens;
}

string TextSerializer::serializeArray(const string& name, const Array<Value>& arr) {
    ostringstream oss;
    const vector<Value> items = arr.toVector();
    oss << "M " << escapeString(name) << ' ' << items.size();
    for (const Value& v : items) {
        oss << ' ' << formatTypedValue(v);
    }
    return oss.str();
}

string TextSerializer::serializeOneLinkedList(const string& name, const OneLinkedList<Value>& list) {
    ostringstream oss;
    const vector<Value> items = list.toVector();
    oss << "F " << escapeString(name) << ' ' << items.size();
    for (const Value& v : items) {
        oss << ' ' << formatTypedValue(v);
    }
    return oss.str();
}

string TextSerializer::serializeDoublyLinkedList(const string& name, const DoublyLinkedList<Value>& list) {
    ostringstream oss;
    const vector<Value> items = list.toVector();
    oss << "L " << escapeString(name) << ' ' << items.size();
    for (const Value& v : items) {
        oss << ' ' << formatTypedValue(v);
    }
    return oss.str();
}

string TextSerializer::serializeStack(const string& name, const Stack<Value>& st) {
    ostringstream oss;
    const vector<Value> items = st.toVectorBottomToTop();
    oss << "S " << escapeString(name) << ' ' << items.size();
    for (const Value& v : items) {
        oss << ' ' << formatTypedValue(v);
    }
    return oss.str();
}

string TextSerializer::serializeQueue(const string& name, const Queue<Value>& q) {
    ostringstream oss;
    const vector<Value> items = q.toVector();
    oss << "Q " << escapeString(name) << ' ' << items.size();
    for (const Value& v : items) {
        oss << ' ' << formatTypedValue(v);
    }
    return oss.str();
}

string TextSerializer::serializeHashTable(const string& name, const HashTable<string, Value>& ht) {
    ostringstream oss;
    const vector<pair<string, Value>> kvs = ht.entries();
    const string mode = (ht.collisionMode() == CollisionMode::LinearProbing) ? "LP" : "DH";
    oss << "H " << escapeString(name) << ' ' << mode << ' ' << ht.capacity() << ' ' << kvs.size();
    for (const auto& kv : kvs) {
        oss << " S:" << escapeString(kv.first) << ' ' << formatTypedValue(kv.second);
    }
    return oss.str();
}

string TextSerializer::serializeTree(const string& name, const CompleteBinaryTree& tree) {
    ostringstream oss;
    const vector<double> items = tree.toBfsVector();
    oss << "T " << escapeString(name) << ' ' << items.size();
    for (double d : items) {
        oss << ' ' << setprecision(15) << d;
    }
    return oss.str();
}

bool TextSerializer::saveDatabase(const Database& db, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }
    out << "# LR3_TEXT v1\n";
    for (const auto& kv : db.arrays()) {
        out << serializeArray(kv.first, kv.second) << '\n';
    }
    for (const auto& kv : db.singleLists()) {
        out << serializeOneLinkedList(kv.first, kv.second) << '\n';
    }
    for (const auto& kv : db.doubleLists()) {
        out << serializeDoublyLinkedList(kv.first, kv.second) << '\n';
    }
    for (const auto& kv : db.stacks()) {
        out << serializeStack(kv.first, kv.second) << '\n';
    }
    for (const auto& kv : db.queues()) {
        out << serializeQueue(kv.first, kv.second) << '\n';
    }
    for (const auto& kv : db.hashTables()) {
        out << serializeHashTable(kv.first, kv.second) << '\n';
    }
    for (const auto& kv : db.trees()) {
        out << serializeTree(kv.first, kv.second) << '\n';
    }
    return out.good();
}

bool TextSerializer::loadDatabase(Database& db, const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    db.clearAll();
    string line;
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }
        const vector<string> tokens = splitTokens(line);
        if (tokens.size() < 3) {
            return false;
        }
        const string& tag = tokens[0];
        string name;
        if (!parseQuotedString(tokens[1], name)) {
            return false;
        }

        if (tag == "M" || tag == "F" || tag == "L" || tag == "S" || tag == "Q") {
            size_t count = 0;
            if (!Value::parseIndexStrict(tokens[2], count) || tokens.size() != 3 + count) {
                return false;
            }
            for (size_t i = 0; i < count; ++i) {
                Value v;
                if (!parseTypedValue(tokens[3 + i], v)) {
                    return false;
                }
                if (tag == "M") db.getOrCreateArray(name).pushBack(v);
                else if (tag == "F") db.getOrCreateSingleList(name).pushBack(v);
                else if (tag == "L") db.getOrCreateDoubleList(name).pushBack(v);
                else if (tag == "S") db.getOrCreateStack(name).push(v);
                else db.getOrCreateQueue(name).push(v);
            }
        } else if (tag == "H") {
            if (tokens.size() < 5) return false;
            const CollisionMode mode = (tokens[2] == "LP")
                                           ? CollisionMode::LinearProbing
                                           : CollisionMode::DoubleHashing;
            size_t cap = 17;
            size_t count = 0;
            if (!Value::parseIndexStrict(tokens[3], cap) ||
                !Value::parseIndexStrict(tokens[4], count) ||
                tokens.size() != 5 + count * 2) {
                return false;
            }
            HashTable<string, Value> ht(cap > 2 ? cap : 17, mode);
            for (size_t i = 0; i < count; ++i) {
                const string& keyTok = tokens[5 + i * 2];
                if (keyTok.rfind("S:", 0) != 0) return false;
                string key;
                Value val;
                if (!parseQuotedString(keyTok.substr(2), key) ||
                    !parseTypedValue(tokens[6 + i * 2], val)) {
                    return false;
                }
                ht.insert(key, val);
            }
            db.getOrCreateHashTable(name, mode) = move(ht);
        } else if (tag == "T") {
            size_t count = 0;
            if (!Value::parseIndexStrict(tokens[2], count) || tokens.size() != 3 + count) {
                return false;
            }
            CompleteBinaryTree& tree = db.getOrCreateTree(name);
            for (size_t i = 0; i < count; ++i) {
                double d = 0.0;
                if (!Value::parseDoubleStrict(tokens[3 + i], d)) {
                    return false;
                }
                tree.insert(d);
            }
        } else {
            return false;
        }
    }
    return true;
}
